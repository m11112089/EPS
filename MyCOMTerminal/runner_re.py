# runner.py

# import os
import threading
import time
import re
import sys
from queue import Empty

from colorama import init, Fore, Style

from serial_manager import SerialManager
from data_parser import DataParser
from macro_manager import MacroManager
from plotter import LivePlotter

import telemetry_parser
from command_registry import ExitException
from commands import register_commands
from command_registry import CommandRegistry
from command_registry import silent_flag
import command_registry


def main():
    # --------------------------------------------------------------------------
    # 1) Initialize colorama for colored output
    # --------------------------------------------------------------------------
    init(autoreset=True)


    # --------------------------------------------------------------------------
    # 2) Generate SerialManager, DataParser, MacroManager, LivePlotter
    # --------------------------------------------------------------------------
    global serial_mgr, data_parser, macro_mgr, plotter
    serial_mgr  = SerialManager(port='COM4', baudrate=115200, timeout=1, write_timeout=1)
    data_parser = DataParser()
    registry    = CommandRegistry()
    plotter     = LivePlotter(data_parser)
    macro_mgr   = MacroManager(serial_send_callable=registry.dispatch)
    


    # --------------------------------------------------------------------------
    # 3) Register commands to the CommandRegistry. register_commands() will 
    #    return a registry that has all predicates and handlers registered.
    # --------------------------------------------------------------------------
    registry = register_commands(registry, serial_mgr, data_parser, macro_mgr, plotter)


    # --------------------------------------------------------------------------
    # 4) (Optional) Generate telemetry_lines list to temporarily store 40 lines 
    #    of Telemetry Packet. (for the use of OBC buffer_read m 160 command)
    # --------------------------------------------------------------------------
    telemetry_lines = []
    pattern = re.compile(r"^address\[[0-9A-Fa-fx]+\] *: *\[[0-9A-Fa-fA-F]{8}\]$")


    # --------------------------------------------------------------------------
    # 5) Open Serial connection and start the background thread process_response
    # --------------------------------------------------------------------------
    serial_mgr.open()
    print("Connection established. Please wait for console to be ready.")

    def process_responses():
        nonlocal telemetry_lines
        while True:
            try:
                line = serial_mgr.get_line(timeout=0.3)
            except Empty:
                continue
            
            # 1) Print the raw response line with timestamp
            timestamp = time.strftime("%Y-%m-%d %H:%M:%S", time.localtime())
            string = f"({timestamp}) >> (COM) {line}"
            if not command_registry.silent_flag:
                print(Fore.GREEN + string + Style.RESET_ALL)

            # 2) Pass the line to DataParser
            event, parsed_sample = data_parser.parse_and_store_data(line)
            if event == "console_ready":
                print("Console is ready!")
            elif event == "command_completed":
                print("Command completed!")

            # 3) Notify MacroManager of the response line
            macro_mgr.notify_response(string)

            # 4) Collect telemetry lines, and parse them when we have 40 lines
            #    (This is for the OBC buffer_read m 160 command)
            if pattern.match(line):
                telemetry_lines.append(line)
                if len(telemetry_lines) == 40:
                    try:
                        parsed_dict = telemetry_parser.parse_telemetry_packet_from_lines(telemetry_lines)
                    except Exception as e:
                        macro_mgr.write_line_to_file(f"[Telemetry Parsing Error] {e}")
                        print(Fore.RED + f"[Telemetry Parsing Error] {e}" + Style.RESET_ALL)
                        telemetry_lines.clear()
                        continue
                    macro_mgr.write_line_to_file("\n>>> Telemetry Packet Analysis Completed")
                    print("\n" + Fore.CYAN + ">>> Telemetry Packet Analysis Completed" + Style.RESET_ALL)
                    for key, val in parsed_dict.items():
                        if isinstance(val, list):
                            macro_mgr.write_line_to_file(f"{key}[{len(val)}]: {val}")
                            print(f"{key}[{len(val)}]: {val}")
                        else:
                            macro_mgr.write_line_to_file(f"{key}: {val}")
                            print(f"{key}: {val}")
                    macro_mgr.write_line_to_file("----------------------------------------\n")
                    print(Fore.CYAN + "----------------------------------------\n" + Style.RESET_ALL)
                    telemetry_lines.clear()

    processing_thread = threading.Thread(target=process_responses, daemon=True)
    processing_thread.start()


    # --------------------------------------------------------------------------
    # CLI Loop: Users input a command, then registry.dispatch(cmd) handles it.
    # --------------------------------------------------------------------------
    try:
        while True:
            # Do not accept new commands if a macro is running
            # (this is a blocking call, so it will wait until the macro is done)
            if macro_mgr.is_active() and getattr(macro_mgr, "awaiting_manual_trigger", False):
                print(Fore.YELLOW + ">> [Macro] Awaiting user to press ENTER to proceed." + Style.RESET_ALL)
                cmd = input("").strip()
                if cmd == "":
                    macro_mgr.proceed_by_enter()
                continue
            elif macro_mgr.is_active():
                time.sleep(0.1)
                continue

            # Reset silent mode for each command
            command_registry.silent_flag = False

            # Get user input
            # Ctrl+D will raise ExitException, which we catch to exit gracefully
            try:
                cmd = input(">> (Usr) ").strip()
            except EOFError:
                raise ExitException()

            # Empty command check
            if not cmd:
                continue


            # Start to process the command that is registered
            # (See also command_registry.py and commands.py for how we register 
            #  commands)
            try:
                registry.dispatch(cmd)
            except ExitException:
                print("Closing the connection.")
                break

    # Ctrl+C will raise KeyboardInterrupt and wil close the connection
    except KeyboardInterrupt:
        print("\nInterrupted by user.")

    # Close all managers before exiting
    finally:
        macro_mgr.close()
        serial_mgr.close()
        print("Connection closed.")



if __name__ == "__main__":
    main()
