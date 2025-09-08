# command_registry.py
import time
silent_flag = False  # Global flag to control silent mode

class ExitException(Exception):
    """
     Raise this exception to exit the CLI loop.
     Do not do anything in the handler.
    """
    pass


class CommandRegistry:
    """
     This class is responsible for storing a list of (predicate, handler) pairs,
     and the logic for dispatching commands.
    """

    def __init__(self):
        # _registry is a list[ (predicate, handler), ... ]
        #  predicate: Callable[[str], bool]
        #  handler:   Callable[[str], None]
        self._registry = []

    def register(self, predicate, handler):
        """
         Method to register a predicate and its corresponding handler.
         predicate(cmd: str) -> bool
         handler(cmd: str)   -> None
         The predicate should return True if the command matches,
         and the handler should perform the action for that command.
         Example:
         self.register(
             lambda cmd: cmd.lower() == "exit",
             lambda cmd: raise ExitException()
         )
        """
        self._registry.append((predicate, handler))

    def dispatch(self, cmd: str):
        """
         Method to dispatch a command. It will iterate through the registered
         predicates and call the corresponding handler if a predicate returns True.
        """
        global silent_flag
        
        if silent_flag:
            silent_flag = False  # Reset silent mode after handling

        # Iterate through the registry and find a matching predicate
        for predicate, handler in self._registry:
            if "--silent" in cmd.lower():
                # If the command contains --silent, we disable the output of 
                # information from the COM port.
                silent_flag = True
                # Remove the silent flag from the command
                cmd = cmd.replace("--silent", "").strip()

            # Check if the predicate matches the command
            if predicate(cmd):
                handler(cmd)
                time.sleep(0.1)  # Sleep to allow the command to be processed
                return

        # If no predicate matched, we do nothing
        return
