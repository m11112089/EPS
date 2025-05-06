from colorama import init, Fore, Style # For colored text in the console
from queue import Queue, Empty
import threading
import serial
import os
import time
import json

# for real-time plot
import re
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
from datetime import datetime
import threading

# For real-time data plot
# data_store = {
#     "PLC System 5V": [],
#     "PLC System 5V Current": [],
#     "PLC System 12V": [],
#     "PLC System 12V Current": [],
#     "PLC System 3.3V": [],
#     "PLC System 1.8V": [],
#     "PLC System 1.2V": [],
#     "Thermal Sensor": [],
#     "PZD 12V": [],
#     "PZD 12V Current": [],
#     "PZD 5V": [],
#     "PZD 3V3": [],
#     "PZD VCH1": [],
#     "PZD VCH2": [],
#     "PZD VCH3": [],
#     "PZD Temp": []
# }

data_store = {
    "PACK1_VSNS[5]": [],
    "PACK1_ISNS": [],
    "PACK1_VSNS_HTR": [],
    "PACK1_ISNS_HTR": [],
    "PACK1_TEMP[2]": [],
    "PACK2_VSNS[5]": [],
    "PACK2_ISNS": [],
    "PACK2_VSNS_HTR": [],
    "PACK2_ISNS_HTR": [],
    "PACK2_TEMP[2]": [],
    "PACK3_VSNS[5]": [],
    "PACK3_ISNS": [],
    "PACK3_VSNS_HTR": [],
    "PACK3_ISNS_HTR": [],
    "PACK3_TEMP[2]": [],
    "PCBA_TEMP[3]": []
}

# data_store = {
#     "ADS A0 Voltag": [],
#     "ADS A1 Voltag": [], 
#     "ADS TMP": []
# }




# data_pattern = re.compile(r"(.+?): ([0-9.]+)")
# data_pattern = re.compile(r"(.+?): (\d+(?:\.\d+)?)$")
data_pattern = re.compile(r"(.+?): \[?([-\d,.\s]+)\]?")
console_ready_pattern = re.compile(r"Build: BOOT")
console_ready_flag = False
command_completed = re.compile(r"CMD")
command_completed_flag = True
adc_background_flag = False

def parse_and_store_data(line):
    global console_ready_flag, command_completed_flag

    if (console_ready_pattern.search(line) is not None) and (not console_ready_flag):
        console_ready_flag = True
        print("Console is ready!")
        return
    
    if (command_completed.search(line) is not None) and (not command_completed_flag):
        command_completed_flag = True
        print("Command completed!")
        return

    match = data_pattern.match(line)
    if match:
        name, value_str = match.groups()
        name = name.strip()
        value_str = value_str.strip()

        try:
            if ',' in value_str:
                value = [float(v.strip()) for v in value_str.split(',')]
            else:
                value = float(value_str)
        except ValueError:
            print(f"Parse error for line: {line}")
            return

        if name in data_store:
            data_store[name].append(value)
            if len(data_store[name]) > 4000:
                data_store[name] = data_store[name][-4000:]



# Initialize the colorama module
init(autoreset=True)

# Settings for the serial port
ser = serial.Serial(
    port = 'COM4',                   # COM port number
    baudrate = 9600,                 # Baud rate
    bytesize = serial.EIGHTBITS,      # Data bits
    parity = serial.PARITY_NONE,      # Parity
    stopbits = serial.STOPBITS_ONE,   # Stop bits   
    timeout = 1,                      # Timeout (9600 = 1)
    write_timeout = 1                 # Write timeout
)

# Do not change the following global variables
buffer_queue = Queue()
flag_ready = False
filename = None
stop_event = threading.Event()
set_scan_size = 0x10000

macro_queue = Queue()
macro_active = False
macro_wait_for = None
macro_completed = False



# Function to send a command to the SEM IP
def send_command(command):
    # with print_lock:
    if ser.is_open:
        # Send the command
        # ser.write(command.encode())
        ser.write((command + "\r").encode())
    else:
        print("COM port is not open.")
    time.sleep(0.15)  # Wait for a while

# Function to clear the console
def clear_console():
    os.system('cls' if os.name == 'nt' else 'clear')

# Function to change the scan size
def change_scan_size(size):
    global set_scan_size
    set_scan_size = size

# Function to execute the script
def execute_script(command):
    print("send command: " + command)
    print("progress in background...")
    send_command(command)

# Thread to receive data and store it in the queue.
def receive_data():
    while not stop_event.is_set():
        if ser.in_waiting > 0:
            data = ser.read(ser.in_waiting)
            # Add each byte to the queue
            for byte in data:
                try:
                    buffer_queue.put(byte, timeout=0.1)
                except queue.Full:
                    print("Queue is full! Dropping data.")

# Thread to process data from the queue and print or handle based on conditions.
def process_data():
    collected_data = bytearray()
    global flag_ready, filename
    global macro_active, macro_wait_for, macro_completed

    while not stop_event.is_set():
        try:
            byte = buffer_queue.get(timeout=0.01)
            collected_data.append(byte)

            if byte == ord('\n'):
                timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
                line = collected_data.decode('ascii', errors='ignore').strip()

                if filename:
                    file.write(f"({timestamp}) {line}\n")
                    if macro_file is not None:
                        print(Fore.GREEN + f"({timestamp}) >> (COM) {line}" + Style.RESET_ALL)    
                else:
                    print(Fore.GREEN + f"({timestamp}) >> (COM) {line}" + Style.RESET_ALL)

                parse_and_store_data(line)

                if macro_active and macro_wait_for and macro_wait_for in line:
                    try:
                        next_step = macro_queue.get_nowait()
                        macro_wait_for = next_step.get("wait_for")
                        next_command = next_step.get("command")
                        print(Fore.YELLOW + f"[Macro] Command: {next_command}" + Style.RESET_ALL)
                        send_command(next_command)
                    except Empty:
                        print(Fore.CYAN + "[Macro] Macro completed!" + Style.RESET_ALL)
                        macro_completed = True
                        macro_active = False
                        macro_wait_for = None

                collected_data = bytearray()

        except Empty:
            pass

import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

def live_plot():
    fig, axs = plt.subplots(4, 4, figsize=(15, 10))
    axs = axs.flatten()

    lines = {}
    for ax, (key, _) in zip(axs, data_store.items()):
        ax.set_title(key)
        ax.set_xlim(0, 4000)
        
        if "VSNS" in key:
            ax.set_ylim(0, 17000)
        else:
            ax.set_ylim(-100, 5000)
        lines[key] = []  

    def update(frame):
        for ax, (key, _) in zip(axs, data_store.items()):
            ax.clear()
            ax.set_title(key)
            ax.set_xlim(0, 4000)
            if "VSNS" in key:
                ax.set_ylim(0, 17000)
            elif "ISNS" in key:
                ax.set_ylim(-100, 1000)
            elif "TEMP" in key:
                ax.set_ylim(2900, 3700)
            else:
                ax.set_ylim(-100, 1500)

            ydata = data_store[key]
            if not ydata:
                continue

            if isinstance(ydata[0], list):
                # Multi-channel data
                num_channels = len(ydata[0])
                for ch in range(num_channels):
                    channel_data = [sample[ch] for sample in ydata]
                    xdata = list(range(len(channel_data)))
                    ax.plot(xdata, channel_data, label=f"Ch{ch}")
            else:
                # Single channel data
                xdata = list(range(len(ydata)))
                ax.plot(xdata, ydata, label=key)
            
            ax.legend()

    ani = FuncAnimation(fig, update, interval=100, save_count=4000)
    plt.tight_layout()
    plt.show()


# Start the receiving and processing threads
receiving_thread = threading.Thread(target=receive_data, daemon=True)
processing_thread = threading.Thread(target=process_data, daemon=True)
receiving_thread.start()
processing_thread.start()


if not ser.is_open:
    ser.open()

try:
    print("Connection established. Please wait for the console to be ready.")
    print("Type 'exit' to quit the communication.")

    # while (not console_ready_flag):
    #     # Wait for the console to be ready
    #     time.sleep(0.1)

    while True:
        # Wait for the user input
        if macro_active and not macro_completed:
            time.sleep(0.1)
            continue
        elif (not command_completed_flag) and (not macro_active):
            time.sleep(0.1)
            continue
        else:
            macro_file = None
            if (filename is not None) and (file is not None) and (not adc_background_flag):
                # file.flush()
                file.close()
                filename = None
                

            command = input(">> (Usr) ")

        if command.lower() == "exit":
            print("Closing the connection.")
            break
        elif command.lower() == "cls":
            clear_console()
        elif command.lower() == "plot":
            live_plot()
        elif command.lower().startswith("size"):
            if " " in command:
                parts = command.split(" ")
                if len(parts) == 2:
                    size = int(parts[1])
                    print(f"{size}")
                else:
                    print("Error: Please specify the size using 'size n'")
            else:
                print("Error: Please specify the size using 'size n'")
            change_scan_size(size)
        # elif command.lower().startswith("scan"):
        #     # Check if '>' or '>>' is in the command
        #     if ">>" in command:
        #         parts = command.split(">>")
        #         if len(parts) == 2:
        #             filename = parts[1].strip()
        #             file = open(filename, "a", encoding="ascii")
        #             execute_script()
        #             file.close()
        #         else:
        #             print("Error: Please specify a filename.")
        #     elif ">" in command:
        #         parts = command.split(">")
        #         if len(parts) == 2:
        #             filename = parts[1].strip()
        #             file = open(filename, "w", encoding="ascii")
        #             execute_script()
        #             file.close()
        #         else:
        #             print("Error: Please specify a filename.")
        #     else:
        #         execute_script()
        elif command.lower().startswith("adc c"):
            # Check if '>' or '>>' is in the command
            if ">>" in command:
                parts = command.split(">>")
                if len(parts) == 2:
                    adc_background_flag = True
                    filename = parts[1].strip()
                    file = open(filename, "a", encoding="ascii")
                    execute_script(parts[0])
                    # file.close()
                else:
                    print("Error: Please specify a filename.")
            elif ">" in command:
                parts = command.split(">")
                if len(parts) == 2:
                    adc_background_flag = True
                    filename = parts[1].strip()
                    file = open(filename, "w", encoding="ascii")
                    execute_script(parts[0])
                else:
                    print("Error: Please specify a filename.")
            else:
                send_command(command)
        elif command.lower().startswith("adc s"):
            for key in data_store:
                data_store[key] = []
                
            if filename is not None:
                adc_background_flag = False
                print("send command: " + command)
                send_command(command)
                file.close()
                filename = None
            else:
                send_command(command)
        elif command.lower().startswith("macro"):
            # 支援類似 macro file.json > log.txt 或 >> log.txt
            macro_file = None
            output_mode = None

            if ">>" in command:
                parts = command.split(">>")
                macro_file = parts[0].split(" ")[1].strip() + ".json"
                output_file = parts[1].strip() + ".txt"
                output_mode = "a"
            elif ">" in command:
                parts = command.split(">")
                macro_file = parts[0].split(" ")[1].strip() + ".json"
                output_file = parts[1].strip() + ".txt"
                output_mode = "w"
            else:
                parts = command.split(" ")
                if len(parts) == 2:
                    macro_file = parts[1].strip() + ".json"
                    output_file = None
                else:
                    print("Usage: macro filename.json > output.txt")
                    continue

            try:
                with open(macro_file, "r") as f:
                    macro_data = json.load(f)

                if isinstance(macro_data, list):
                    while not macro_queue.empty():
                        macro_queue.get()
                    for step in macro_data:
                        macro_queue.put(step)
                    macro_active = True
                    macro_completed = False

                    if output_file:
                        filename = output_file
                        file = open(filename, output_mode, encoding="ascii")
                        print(Fore.CYAN + f"[Macro] Logging to file: {filename}" + Style.RESET_ALL)

                    first_step = macro_queue.get()
                    macro_wait_for = first_step.get("wait_for")
                    first_command = first_step.get("command")
                    print(Fore.YELLOW + "[Macro] Started macro from file." + Style.RESET_ALL)
                    print(Fore.YELLOW + f"[Macro] Command: {first_command}" + Style.RESET_ALL)
                    send_command(first_command)
                else:
                    print("Error: JSON must be an array of steps.")
            except Exception as e:
                print("Error loading macro:", e)
        else:
            send_command(command)

except KeyboardInterrupt:
    print("Communication interrupted.")

finally:
    if filename is not None:
        file.close()
        filename = None
    stop_event.set()
    # wait for the thread to finish
    receiving_thread.join() 
    # Close the serial port
    if ser.is_open:
        ser.close()
    print("Connection closed.")
