# tctm/serial_manager.py

import threading
import serial
import time
from queue import Queue, Empty

class SerialManager:
    """
    負責建立串列埠連線、啟動接收執行緒，並將收到的 bytes 推到 internal queue。
    外部可使用 get_line() 或 get_byte() 讀取資料。
    """
    def __init__(self, port='COM4', baudrate=9600, timeout=1, write_timeout=1):
        self.port = port
        self.baudrate = baudrate
        self.timeout = timeout
        self.write_timeout = write_timeout

        self.ser = serial.Serial(
            port=self.port,
            baudrate=self.baudrate,
            bytesize=serial.EIGHTBITS,
            parity=serial.PARITY_NONE,
            stopbits=serial.STOPBITS_ONE,
            timeout=self.timeout,
            write_timeout=self.write_timeout
        )

        self.buffer_queue = Queue()       # 儲存接收到的原始 byte
        self.stop_event = threading.Event()
        self._receiving_thread = None

    def open(self):
        """開啟串列埠，並啟動接收執行緒。"""
        if not self.ser.is_open:
            self.ser.open()
        self.stop_event.clear()
        self._receiving_thread = threading.Thread(target=self._receive_data, daemon=True)
        self._receiving_thread.start()

    def close(self):
        """停止執行緒並關閉串列埠。"""
        self.stop_event.set()
        if self._receiving_thread:
            self._receiving_thread.join(timeout=1)
        if self.ser.is_open:
            self.ser.close()

    def send_command(self, command: str):
        """
        傳送一個 command，例如 "adc c 0x1234"（內含換行符號自動處理）。
        """
        if self.ser.is_open:
            # 在末尾自動加上 "\r\n"，若不需要可自行調整
            self.ser.write((command + "\r\n").encode('ascii'))
            # 給對方完整接收與回應的時間
            time.sleep(0.15)
        else:
            raise IOError("Serial port is not open.")

    def _receive_data(self):
        """
        背景執行緒：不斷讀取 ser.in_waiting，並將 byte 放到 buffer_queue。
        """
        while not self.stop_event.is_set():
            try:
                if self.ser.in_waiting > 0:
                    data = self.ser.read(self.ser.in_waiting)
                    for b in data:
                        self.buffer_queue.put(b, timeout=0.1)
                else:
                    time.sleep(0.01)
            except Exception:
                # 若 queue 滿、連線中斷等，都忽略或印錯誤即可
                continue

    def get_line(self, timeout: float = 0.1) -> str:
        """
        從 queue 取得一行 ASCII，回傳處理好的字串（已經 strip）。
        如果在 timeout 內沒收到換行，拋 Empty 例外。
        """
        collected = bytearray()
        start = time.time()
        while True:
            try:
                b = self.buffer_queue.get(timeout=timeout)
                collected.append(b)
                if b == ord('\n'):
                    # 直接回傳 decode、strip 後的結果
                    return collected.decode('ascii', errors='ignore').strip()
            except Empty:
                if time.time() - start > timeout:
                    raise Empty
                # 若只是等候下一個 byte，可以繼續迴圈

    def get_byte(self, timeout: float = 0.1) -> int:
        """
        直接取一個 byte，回傳 int。若超時，拋 Empty 例外。
        """
        return self.buffer_queue.get(timeout=timeout)
