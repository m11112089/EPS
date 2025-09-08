# tctm/macro_manager.py

import json
from queue import Queue, Empty
from threading import Lock
import time

class MacroManager:
    """
    Load and execute a sequence of commands as a macro from a JSON file.
    step = {"command": "<COMMAND>", "wait_for": "<STRING>"}
    """
    def __init__(self, serial_send_callable):
        # self.serial_send is a callable that sends commands to the serial port.
        self.serial_send = serial_send_callable

        self.macro_queue = Queue()
        self.macro_active = False
        self.macro_wait_for = None
        self.macro_completed = False

        self.log_file = None
        self.lock = Lock()    # Thread-safe access to log_file

        # Flag to indicate if the macro is waiting for manual input
        self.awaiting_manual_trigger = False 

    def load_macro(self, json_path: str, log_path: str = None, append: bool = False):
        """
        Load operations from a JSON file and start the macro.
        If log_path is specified, it will write the received responses to a file.
        """
        with open(json_path, 'r', encoding='ascii') as f:
            data = json.load(f)

        if not isinstance(data, list):
            raise ValueError("Macro JSON must be an array of steps.")

        # Clear the queue before loading new macro
        while not self.macro_queue.empty():
            try:
                self.macro_queue.get_nowait()
            except Empty:
                break

        # Put each step into the queue
        for step in data:
            if "wait_for" not in step or "command" not in step:
                raise ValueError("Each step must contain 'wait_for' and 'command'.")
            self.macro_queue.put(step)

        # Initialize macro state
        self.macro_active = True
        self.macro_completed = False
        self.macro_wait_for = None

        # Initialize log file if log_path is specified
        if log_path:
            mode = 'a' if append else 'w'
            self.log_file = open(log_path, mode, encoding='ascii')
        else:
            self.log_file = None

        # Start executing the first command
        first_step = self.macro_queue.get()
        self.macro_wait_for = first_step["wait_for"]
        cmd = first_step["command"]
        self.serial_send(cmd)

    def _proceed_to_next(self):
        """
        Internal method to proceed to the next command in the macro.
        This is called when the current command's response has been processed.
        """
        try:
            next_step = self.macro_queue.get_nowait()
            self.macro_wait_for = next_step["wait_for"]
            next_cmd = next_step["command"]
            self.serial_send(next_cmd)
        except Empty:
            self.macro_completed = True
            self.macro_active = False
            self.macro_wait_for = None
            if self.log_file:
                self.log_file.close()

    # Method to manually trigger the next command
    def proceed_by_enter(self):  
        if self.awaiting_manual_trigger:
            self.awaiting_manual_trigger = False
            self._proceed_to_next()


    def notify_response(self, line: str):
        """
        When the upper layer receives a line of response, call this method to let
        MacroManager check if it matches wait_for. If it matches, execute the next 
        command; if the queue is empty, it means the macro is completed. At the 
        same time, if log_file is specified, write this line to the file.
        """
        if self.log_file:
            with self.lock:
                # timestamp = f"({line[:19]}) " if len(line) >= 19 else ""
                self.log_file.write(line + "\n")

        # If wait_for is a special string, we check if the line contains it.
        # Receive string "<NO_WAIT>" means no waiting, just execute the next command.
        if self.macro_wait_for == "<NO_WAIT>":
            self._proceed_to_next()
        # If wait_for is "<ENTER>", it is an interactive command,
        # we do not check the line, just wait for user input.
        elif self.macro_wait_for == "<ENTER>":
            # trigger = input(">> (Usr) [Macro] Awaiting user to press ENTER to proceed.")
            self.awaiting_manual_trigger = True
        # Otherwise, we check if the line contains the wait_for string.
        else:
            if self.macro_active and self.macro_wait_for and self.macro_wait_for in line:
                self._proceed_to_next()

    def is_active(self) -> bool:
        return self.macro_active

    def write_line_to_file(self, line: str):
        """
        Provide a method to write a line to the log file if it is open.
        Mainly used for parsed telemetry data or other information
        that needs to be logged during macro execution.
        """
        if self.log_file:
            with self.lock:
                # timestamp = f"({line[:19]}) " if len(line) >= 19 else ""
                self.log_file.write(line + "\n")

    def close(self):
        # Close the log file if it is open
        if self.log_file and not self.log_file.closed:
            self.log_file.close()
