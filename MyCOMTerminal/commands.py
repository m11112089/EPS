# commands.py

import os
from functools import partial
from command_registry import CommandRegistry, ExitException
from colorama import Fore, Style

"""
In this module, we define a set of command predicates and their corresponding handlers.
Each predicate is a function that checks if a command matches a specific pattern,
and each handler is a function that performs the action for that command.
The `register_commands` function will take a `CommandRegistry` instance and register
all the predicates and handlers defined in this module.
"""


# ==============================================================================
# Predicates and handlers definition start here.
# ==============================================================================

# ==============================================================================
# Generic commands for the CLI to every platform. These commands are not platform
# -specific and can be used across different systems.
# ==============================================================================


# ------------------------------------------------------------------------------
# Default command
# This command is the default handler for any command that does not match
# any specific predicate. It sends the command to the SerialManager.
# NOTE: This should be the last command registered in the CommandRegistry.
# ------------------------------------------------------------------------------
def predicate_default(cmd: str) -> bool:
    return True

def handler_default(serial_mgr, cmd: str):
    serial_mgr.send_command(cmd)

# ------------------------------------------------------------------------------
# Exit command
# This command allows the user to exit the CLI loop.
# ------------------------------------------------------------------------------
def predicate_exit(cmd: str) -> bool:
    return cmd.lower() == "exit"

def handler_exit(cmd: str):
    # 丟出 ExitException 讓 runner.py 跳出主迴圈
    raise ExitException()

# ------------------------------------------------------------------------------
# Clear screen command
# This command clears the console screen.
# ------------------------------------------------------------------------------
def predicate_cls(cmd: str) -> bool:
    return cmd.lower() == "cls"

def handler_cls(cmd: str):
    os.system('cls' if os.name == 'nt' else 'clear')

# ------------------------------------------------------------------------------
# Plot command
# This command starts the live plotting of data.
# ------------------------------------------------------------------------------
def predicate_plot(cmd: str) -> bool:
    return cmd.lower() == "plot"

def handler_plot(plotter, cmd: str):
    plotter.start()


# ==============================================================================
# User-defined commands for the CLI.
# These commands are specific to the functionality of the application and are
# registered in the CommandRegistry.
# ==============================================================================


# ------------------------------------------------------------------------------
# Size command
# I forget the purpose of this command XD
# ------------------------------------------------------------------------------
def predicate_size(cmd: str) -> bool:
    parts = cmd.strip().split()
    return len(parts) == 2 and parts[0].lower() == "size" and parts[1].isdigit()

def handler_size(cmd: str):
    size = int(cmd.strip().split()[1])
    print(f"Set scan size to {size}")

# ------------------------------------------------------------------------------
# ADC command with 'c' option ("adc c ...", for OCT project)
# This command handles ADC commands with 'c' option, which can redirect output
# to a file using '>' or '>>'.
# ------------------------------------------------------------------------------
def predicate_adc_c(cmd: str) -> bool:
    return cmd.lower().startswith("adc c")

def handler_adc_c(serial_mgr, cmd: str):
    if ">>" in cmd or ">" in cmd:
        if ">>" in cmd:
            main_cmd, outfile = cmd.split(">>", 1)
            mode = "a"
        else:
            main_cmd, outfile = cmd.split(">", 1)
            mode = "w"
        main_cmd = main_cmd.strip()
        outfile = outfile.strip()
        try:
            f = open(outfile, mode, encoding='ascii')
        except Exception as e:
            print("Cannot open the file:", e)
            return
        # 先送 command
        serial_mgr.send_command(main_cmd)
        f.close()
    else:
        serial_mgr.send_command(cmd)

# ------------------------------------------------------------------------------
# ADC command with 's' option ("adc s ...", for OCT project)
# This command clears the data store and sends the ADC command with 's' option.
# ------------------------------------------------------------------------------
def predicate_adc_s(cmd: str) -> bool:
    return cmd.lower().startswith("adc s")

def handler_adc_s(serial_mgr, data_parser, cmd: str):
    # clear data_store in data_parser
    for k in data_parser.data_store:
        data_parser.data_store[k].clear()
    serial_mgr.send_command(cmd)

# ------------------------------------------------------------------------------
# Macro command ("macro ...", for OCT project)
# This command handles macro commands, which can redirect output to a file
# using '>' or '>>'.
# ------------------------------------------------------------------------------
def predicate_macro(cmd: str) -> bool:
    return cmd.lower().startswith("macro")

def handler_macro(macro_mgr, cmd: str):
    out_mode = None
    out_file = None

    if ">>" in cmd:
        parts = cmd.split(">>")
        macro_file = parts[0].split()[1].strip()
        out_file = parts[1].strip()
        out_mode = "a"
    elif ">" in cmd:
        parts = cmd.split(">")
        macro_file = parts[0].split()[1].strip()
        out_file = parts[1].strip()
        out_mode = "w"
    else:
        parts = cmd.split()
        if len(parts) == 2:
            macro_file = parts[1].strip()
        else:
            print("Usage: macro <filename.json> [> log.txt] 或 >>")
            return

    if not macro_file.endswith(".json"):
        macro_file += ".json"

    try:
        macro_mgr.load_macro(
            json_path=macro_file,
            log_path=out_file,
            append=(out_mode == "a")
        )
        print(Fore.CYAN + f"[Macro] Started: {macro_file}" + Style.RESET_ALL)
    except Exception as e:
        print("Error loading macro:", e)




# ==============================================================================
# Function to register necessary commands into the CommandRegistry.
# Feel free to add more commands as needed or modify existing ones.
# It is recommended to comment out commands that are not used to avoid collision
# with other existed commands.
# ==============================================================================

# Register all commands into the CommandRegistry
def register_commands(registry: CommandRegistry,
                      serial_mgr, data_parser, macro_mgr, plotter):
    """
     Put all predicate + handler pairs into the provided registry.
     The handlers will directly use the serial_mgr, data_parser, macro_mgr, and 
     plotter objects.
    """

    # Register the generic commands in the CommandRegistry instance
    registry.register(predicate_exit, handler_exit)
    registry.register(predicate_cls, handler_cls)

    # Register the plotter module command (see also plotter.py)
    registry.register(predicate_plot, partial(handler_plot, plotter))

    # I forget the purpose of this command XD. Therefore, I commented it out.
    # registry.register(predicate_size, handler_size) 

    # Register the user-defined commands for project OCT
    registry.register(predicate_adc_c, partial(handler_adc_c, serial_mgr))
    registry.register(predicate_adc_s, partial(handler_adc_s, serial_mgr, data_parser))
    registry.register(predicate_macro, partial(handler_macro, macro_mgr))
    
    # This should be the last command registered, as it catches all unmatched commands.
    registry.register(predicate_default, partial(handler_default, serial_mgr))

    return registry
