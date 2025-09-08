# tctm/data_parser.py

import re

class DataParser:
    """
    負責解析單行字串：偵測 Console Ready、Command Completed、以及 sensor data，
    若讀到 sensor data，則存到 data_store。
    """
    def __init__(self):
        # 範例 data_store，可依照實際 TCTM 做擴充
        # self.data_store = {
        #     "PACK1_VSNS[5]": [],
        #     "PACK1_ISNS": [],
        #     "PACK1_VSNS_HTR": [],
        #     "PACK1_ISNS_HTR": [],
        #     "PACK1_TEMP[2]": [],

        #     "PACK2_VSNS[5]": [],
        #     "PACK2_ISNS": [],
        #     "PACK2_VSNS_HTR": [],
        #     "PACK2_ISNS_HTR": [],
        #     "PACK2_TEMP[2]": [],

        #     "PACK3_VSNS[5]": [],
        #     "PACK3_ISNS": [],
        #     "PACK3_VSNS_HTR": [],
        #     "PACK3_ISNS_HTR": [],
        #     "PACK3_TEMP[2]": [],

        #     "PCBA_TEMP[3]": []
        # }

        self.data_store = {
            "PLC System 5V": [],
            "PLC System 5V Current": [],
            "PLC System 12V": [],
            "PLC System 12V Current": [],
            "PLC System 3.3V": [],
            "PLC System 1.8V": [],
            "PLC System 1.2V": [],
            "Thermal Sensor": [],
            "PZD 12V": [],
            "PZD 12V Current": [],
            "PZD 5V": [],
            "PZD 3V3": [],
            "PZD VCH1": [],
            "PZD VCH2": [],
            "PZD VCH3": [],
            "PZD Temp": []
        }

        # Regex patterns
        self.console_ready_pattern = re.compile(r"Build: BOOT")
        self.command_completed_pattern = re.compile(r"CMD")
        # self.data_pattern = re.compile(r"(.+?): \[?([-\d,.\s]+)\]?")
        self.data_pattern = re.compile(r"(.+?): (\d+(?:\.\d+)?)$")

        # Flags
        self.console_ready_flag = False
        self.command_completed_flag = True  # 預設可以下一筆命令

    def parse_and_store_data(self, line: str):
        """
        解析一行字串，並更新 internal flags 或 data_store。
        回傳 (event, parsed)：
          - event = "console_ready", "command_completed", "data", 或 None
          - parsed = 若 event=="data"，則回傳 (name, value)，否則為 None
        """
        # 1) Console ready?
        if (not self.console_ready_flag) and self.console_ready_pattern.search(line):
            self.console_ready_flag = True
            return "console_ready", None

        # 2) Command completed?
        if (not self.command_completed_flag) and self.command_completed_pattern.search(line):
            self.command_completed_flag = True
            return "command_completed", None

        # 3) Sensor data?
        match = self.data_pattern.match(line)
        if match:
            name, value_str = match.groups()
            name = name.strip()
            value_str = value_str.strip()

            try:
                if ',' in value_str:
                    # 多通道
                    value = [float(v.strip()) for v in value_str.split(',')]
                else:
                    value = float(value_str)
            except ValueError:
                # 若轉換失敗，忽略
                return None, None

            # 如果 name 在我們的 data_store 裡，就 append
            if name in self.data_store:
                self.data_store[name].append(value)
                # 避免 data 太長，只留最新 4000 筆
                if len(self.data_store[name]) > 4000:
                    self.data_store[name] = self.data_store[name][-4000:]
                return "data", (name, value)

        return None, None
