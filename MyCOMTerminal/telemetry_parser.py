# telemetry_parser.py

import sys
from typing import List


def hexword_to_bytes(hexword: str) -> bytes:
    """
    將 8 字元長的 hex 字串（例如 "9be005aa"）轉為 4 字節的 bytes，
    採 Big‐Endian（最左邊 2 個 hex => 第一個 byte）。
    """
    hexword = hexword.strip()
    if len(hexword) != 8:
        raise ValueError(f"Expected 8‐char hex, got '{hexword}' (len={len(hexword)})")
    return bytes([
        int(hexword[0:2], 16),
        int(hexword[2:4], 16),
        int(hexword[4:6], 16),
        int(hexword[6:8], 16),
    ])


def read_uint8(buf: bytearray, offset: int) -> int:
    """從 buf[offset] 直接拿一個 byte，回傳 0~255 的整數。"""
    return buf[offset]


def read_uint16(buf: bytearray, offset: int) -> int:
    """
    讀取 buf[offset], buf[offset+1] 兩個 byte，視為大端 (Big‐Endian) 的 unsigned 16‐bit。
    回傳 0~65535。
    """
    return (buf[offset] << 8) | buf[offset + 1]


def read_int16(buf: bytearray, offset: int) -> int:
    """
    讀取 buf[offset], buf[offset+1] 兩個 byte，大端 (Big‐Endian) 的 signed 16‐bit (two's complement)。
    """
    raw = (buf[offset] << 8) | buf[offset + 1]
    if raw & 0x8000:
        return raw - (1 << 16)
    else:
        return raw


def parse_telemetry_packet(buf: bytearray) -> dict:
    """
    依照 Telemetry Packet 定義，將一個 160-byte buffer 解析成 dict，
    並同時把 OUT_V 與 OUT_I 各 16 個元素拆成子群：
      - OUT_VSNS_3V3         → buf[26: (26 + 2*4)]   (4 個 uint16)
      - OUT_VSNS_5V          → buf[(26+8):(26+16)]   (4 個 uint16)
      - OUT_VSNS_12V         → buf[(26+16):(26+20)]  (2 個 uint16)
      - OUT_VSNS_ALW_ON_3V3  → buf[(26+20):(26+24)]  (2 個 uint16)
      - OUT_VSNS_ALW_ON_5V   → buf[(26+24):(26+28)]  (2 個 uint16)
      - OUT_VSNS_ALW_ON_VBAT → buf[(26+28):(26+32)]  (2 個 uint16)
      - OUT_ISNS_3V3         → buf[58: (58 + 2*4)]   (4 個 uint16)
      - OUT_ISNS_5V          → buf[(58+8):(58+16)]   (4 個 uint16)
      - OUT_ISNS_12V         → buf[(58+16):(58+20)]  (2 個 uint16)
      - OUT_ISNS_ALW_ON_3V3  → buf[(58+20):(58+24)]  (2 個 uint16)
      - OUT_ISNS_ALW_ON_5V   → buf[(58+24):(58+28)]  (2 個 uint16)
      - OUT_ISNS_ALW_ON_VBAT → buf[(58+28):(58+32)]  (2 個 uint16)
    其他欄位維持和原本一樣。
    """
    result = {}

    # --- 基本欄位 ---
    result["DATA_LEN"] = read_uint8(buf, 0)   # offset=0, 1 byte
    result["REGISTER"] = read_uint8(buf, 1)   # offset=1, 1 byte

    if result["REGISTER"] == 0xE0:

        # --- SPX (4×uint16) offset=2 ~ 9 ---
        spx = [read_uint16(buf, 2 + 2*i) for i in range(4)]
        result["SPX"] = spx

        # --- SPY (4×uint16) offset=10 ~ 17 ---
        spy = [read_uint16(buf, 10 + 2*i) for i in range(4)]
        result["SPY"] = spy

        # --- SPZ (4×uint16) offset=18 ~ 25 ---
        spz = [read_uint16(buf, 18 + 2*i) for i in range(4)]
        result["SPZ"] = spz

        # --- OUT_V 原本 offset=26, 共 16 個 uint16 ---
        # 先讀整組 OUT_V 放到暫存
        out_v = [read_uint16(buf, 26 + 2*i) for i in range(16)]

        # 拆分成 6 個子 key
        # OUT_VSNS_3V3         = out_v[0:4]
        # OUT_VSNS_5V          = out_v[4:8]
        # OUT_VSNS_12V         = out_v[8:10]
        # OUT_VSNS_ALW_ON_3V3  = out_v[10:12]
        # OUT_VSNS_ALW_ON_5V   = out_v[12:14]
        # OUT_VSNS_ALW_ON_VBAT = out_v[14:16]
        result["OUT_VSNS_3V3"]         = out_v[0:4]
        result["OUT_VSNS_5V"]          = out_v[4:8]
        result["OUT_VSNS_12V"]         = out_v[8:10]
        result["OUT_VSNS_ALW_ON_3V3"]  = out_v[10:12]
        result["OUT_VSNS_ALW_ON_5V"]   = out_v[12:14]
        result["OUT_VSNS_ALW_ON_VBAT"] = out_v[14:16]

        # --- OUT_I 原本 offset=58, 共 16 個 uint16 ---
        out_i = [read_uint16(buf, 58 + 2*i) for i in range(16)]

        # 拆分成 6 個子 key
        # OUT_ISNS_3V3         = out_i[0:4]
        # OUT_ISNS_5V          = out_i[4:8]
        # OUT_ISNS_12V         = out_i[8:10]
        # OUT_ISNS_ALW_ON_3V3  = out_i[10:12]
        # OUT_ISNS_ALW_ON_5V   = out_i[12:14]
        # OUT_ISNS_ALW_ON_VBAT = out_i[14:16]
        result["OUT_ISNS_3V3"]         = out_i[0:4]
        result["OUT_ISNS_5V"]          = out_i[4:8]
        result["OUT_ISNS_12V"]         = out_i[8:10]
        result["OUT_ISNS_ALW_ON_3V3"]  = out_i[10:12]
        result["OUT_ISNS_ALW_ON_5V"]   = out_i[12:14]
        result["OUT_ISNS_ALW_ON_VBAT"] = out_i[14:16]

        # --- PACK1_V (offset=90, 5×uint16) ---
        pack1_v = [read_uint16(buf, 90 + 2*i) for i in range(5)]
        result["PACK1_V"] = pack1_v

        # --- PACK1_I (offset=100, int16) ---
        result["PACK1_I"] = read_int16(buf, 100)

        # --- HTR1_V (offset=102, uint16) ---
        result["HTR1_V"] = read_uint16(buf, 102)

        # --- HTR1_I (offset=104, uint16) ---
        result["HTR1_I"] = read_uint16(buf, 104)

        # --- PACK1_T (offset=106, 2×uint16) ---
        pack1_t = [read_uint16(buf, 106 + 2*i) for i in range(2)]
        result["PACK1_T"] = pack1_t

        # --- PACK2_V (offset=110, 5×uint16) ---
        pack2_v = [read_uint16(buf, 110 + 2*i) for i in range(5)]
        result["PACK2_V"] = pack2_v

        # --- PACK2_I (offset=120, int16) ---
        result["PACK2_I"] = read_int16(buf, 120)

        # --- HTR2_V (offset=122, uint16) ---
        result["HTR2_V"] = read_uint16(buf, 122)

        # --- HTR2_I (offset=124, uint16) ---
        result["HTR2_I"] = read_uint16(buf, 124)

        # --- PACK2_T (offset=126, 2×uint16) ---
        pack2_t = [read_uint16(buf, 126 + 2*i) for i in range(2)]
        result["PACK2_T"] = pack2_t

        # --- PACK3_V (offset=130, 5×uint16) ---
        pack3_v = [read_uint16(buf, 130 + 2*i) for i in range(5)]
        result["PACK3_V"] = pack3_v

        # --- PACK3_I (offset=140, int16) ---
        result["PACK3_I"] = read_int16(buf, 140)

        # --- HTR3_V (offset=142, uint16) ---
        result["HTR3_V"] = read_uint16(buf, 142)

        # --- HTR3_I (offset=144, uint16) ---
        result["HTR3_I"] = read_uint16(buf, 144)

        # --- PACK3_T (offset=146, 2×uint16) ---
        pack3_t = [read_uint16(buf, 146 + 2*i) for i in range(2)]
        result["PACK3_T"] = pack3_t

        # --- PCBA_T (offset=150, 3×uint16) ---
        pcba_t = [read_uint16(buf, 150 + 2*i) for i in range(3)]
        result["PCBA_T"] = pcba_t

        # --- CHECKSUM (offset=156, uint8) ---
        result["CHECKSUM"] = read_uint8(buf, 156)
    elif result["REGISTER"] == 0xE1:
        # --- MODE offset = 2 ---
        if read_uint8(buf, 2) == 0b00000000:
            result["MODE"] = "Critical Mode"
        elif read_uint8(buf, 2) == 0b00100000:
            result["MODE"] = "Safe Mode"
        elif read_uint8(buf, 2) == 0b01000000:
            result["MODE"] = "Normal Mode"
        elif read_uint8(buf, 2) == 0b01100000:
            result["MODE"] = "Full Mode"
        elif read_uint8(buf, 2) == 0b10000000:
            result["MODE"] = "Initialization Mode"
        else:
            result["MODE"] = "Unknown Mode"

        # --- BOOTS offset = 3 ~ 4 ---
        result["BOOTS"] = read_uint16(buf, 3)

        # --- REASON offset = 5
        if read_uint8(buf, 5) == 0b00000000:
            result["REASON"] = "Unknown reset"
        elif read_uint8(buf, 5) == 0b01000000:
            result["REASON"] = "internal WDT Reset"
        elif read_uint8(buf, 5) == 0b10000000:
            result["REASON"] = "external WDT Reset"
        elif read_uint8(buf, 5) == 0b11000000:
            result["REASON"] = "Reset command"
        else:
            result["REASON"] = "Unknown"

        # --- RSVD offset = 6 ~ 9 ---

        # --- PACK1_INFO offset = 10 ~ 20 ---
        result["PACK1_SOC"] = read_uint8(buf, 10)
        result["PACK1_nCycle"] = read_uint16(buf, 11)
        result["PACK1_maxBatTemp1"] = read_uint16(buf, 13)
        result["PACK1_maxBatTemp2"] = read_uint16(buf, 15)
        result["PACK1_minBatTemp1"] = read_uint16(buf, 17)
        result["PACK1_minBatTemp2"] = read_uint16(buf, 19)

        # --- PACK1_INFO offset = 21 ~ 31 ---
        result["PACK2_SOC"] = read_uint8(buf, 21)
        result["PACK2_nCycle"] = read_uint16(buf, 22)
        result["PACK2_maxBatTemp1"] = read_uint16(buf, 24)
        result["PACK2_maxBatTemp2"] = read_uint16(buf, 26)
        result["PACK2_minBatTemp1"] = read_uint16(buf, 28)
        result["PACK2_minBatTemp2"] = read_uint16(buf, 30)

        # --- PACK3_INFO offset = 32 ~ 42 ---
        result["PACK3_SOC"] = read_uint8(buf, 32)
        result["PACK3_nCycle"] = read_uint16(buf, 33)
        result["PACK3_maxBatTemp1"] = read_uint16(buf, 35)
        result["PACK3_maxBatTemp2"] = read_uint16(buf, 37)
        result["PACK3_minBatTemp1"] = read_uint16(buf, 39)
        result["PACK3_minBatTemp2"] = read_uint16(buf, 41)

        # --- RSVD1 offset = 43 ~ 74 ---

        # --- CHECKSUM offset = 75 ---
        result["CHECKSUM"] = read_uint8(buf, 75)

    elif result["REGISTER"] == 0xE2:
        # --- IN_CONF = 2 ~ 3 ---
        in_conf = read_uint16(buf, 2)
        sp_mapping = {
            0b00: "Enable controller",
            0b01: "Disable panel",
            0b10: "Enable panel",
            0b11: "Unknown"
        }
        result["SPX_CONF"] = sp_mapping[(in_conf >> 14) & 0b11]
        result["SPY_CONF"] = sp_mapping[(in_conf >> 12) & 0b11]
        result["SPZ_CONF"] = sp_mapping[(in_conf >> 10) & 0b11]

        # --- PWR_SRC = 4 ---
        pwr_src = read_uint8(buf, 4)  
        if (pwr_src >> 7) & 0b1 == 0b0:
            result["TO_L-PDU"] = "Enable"
        elif (pwr_src >> 7) & 0b1 == 0b1:
            result["TO_L-PDU"] = "Disable"

        if (pwr_src >> 6) & 0b1 == 0b0:
            result["TO_EXT"] = "Enable"
        elif (pwr_src >> 6) & 0b1 == 0b1:
            result["TO_EXT"] = "Disable"

        if (pwr_src >> 4) & 0b11 == 0b00:
            result["PWR_SRC"] = "Enable Controller"
        elif (pwr_src >> 4) & 0b11 == 0b01:
            result["PWR_SRC"] = "Switch to battery"
        elif (pwr_src >> 4) & 0b11 == 0b10:
            result["PWR_SRC"] = "Switch to solar panels"
        elif (pwr_src >> 4) & 0b11 == 0b11:
            result["PWR_SRC"] = "Unknown"

        # --- CHG_CONF = 5 ---
        charger_mapping = {
            0b00: "Enable Controller",
            0b01: "Disable charger",
            0b10: "Enable charger",
            0b11: "Unknown"
        }
        chg_conf = read_uint8(buf, 5)
        if (chg_conf >> 7) & 0b1 == 0b0:
            result["CHG_MPPT"] = "Disable SW MPPT"    
        elif (chg_conf >> 7) & 0b1 == 0b1:
            result["CHG_MPPT"] = "Enable SW MPPT"
        
        if (chg_conf >> 6) & 0b1 == 0b00:
            result["JEITA"] = "Disable"
        elif (chg_conf >> 6) & 0b1 == 0b01:
            result["JEITA"] = "Enable"

        result["CHG1_CONF"] = charger_mapping[(chg_conf >> 4) & 0b11]
        result["CHG2_CONF"] = charger_mapping[(chg_conf >> 2) & 0b11]
        result["CHG3_CONF"] = charger_mapping[(chg_conf >> 0) & 0b11]
        
        # --- CHG#1_CONF = 6 ~ 7 ---
        result["CHG1_CONF"] = read_uint16(buf, 6)

        # --- CHG#2_CONF = 8 ~ 9 ---
        result["CHG2_CONF"] = read_uint16(buf, 8)

        # --- CHG#3_CONF = 10 ~ 11 ---
        result["CHG3_CONF"] = read_uint16(buf, 10)

        # --- HTR_CONF = 12 ---\
        heater_mapping = {
            0b00: "Enable controller",
            0b01: "Disable heater",
            0b10: "Enable heater",
            0b11: "Unknown"
        }
        htr_conf = read_uint8(buf, 12)
        result["HTR1_CONF"] = heater_mapping[(htr_conf >> 6) & 0b11]
        result["HTR2_CONF"] = heater_mapping[(htr_conf >> 4) & 0b11]
        result["HTR3_CONF"] = heater_mapping[(htr_conf >> 2) & 0b11]

        # --- HTR_UT_TH = 13 ~ 14 ---
        result["HTR_UT_TH"] = read_uint16(buf, 13)

        # --- HTR_OT_TH = 15 ~ 16 ---
        result["HTR_OT_TH"] = read_uint16(buf, 15)

        # --- NRM_TH = 17 ~ 18 ---
        result["NRM_TH"] = read_uint16(buf, 17)

        # --- SAFE_TH = 19 ~ 20 ---
        result["SAFE_TH"] = read_uint16(buf, 19)

        # --- CRIT_TH = 21 ~ 22 ---
        result["CRIT_TH"] = read_uint16(buf, 21)

        # --- RSVD = 23 ---

        # --- MODE_CTRL = 24 ---
        if read_uint8(buf, 24) == 0x00:
            result["MODE_CTRL"] = "Off"
        elif read_uint8(buf, 24) == 0x80:
            result["MODE_CTRL"] = "On"
        else:
            result["MODE_CTRL"] = "Unknown"

        # --- FULL_CONF = 25 ~ 26 ---
        result["FULL_CONF"] = read_uint16(buf, 25)

        # --- NRM_CONF = 27 ~ 28 ---
        result["NRM_CONF"] = read_uint16(buf, 27)

        # --- SAFE_CONF = 29 ~ 30 ---
        result["SAFE_CONF"] = read_uint16(buf, 29)

        # --- CRIT_CONF = 31 ~ 32 ---
        result["CRIT_CONF"] = read_uint16(buf, 31)

        # --- INIT_CONF = 33 ~ 34 ---
        result["INIT_CONF"] = read_uint16(buf, 33)

        # --- CHECKSUM = 35 ---
        result["CHECKSUM"] = read_uint8(buf, 35)
    elif result["REGISTER"] == 0xE3:
        # --- HW_VER = 2 ---
        result["HW_VER"] = read_uint8(buf, 2)

        # --- SW_VER = 3 ---
        result["SW_VER"] = read_uint8(buf, 2)

        # --- CHECKSUM = 4 ---
        result["CHECKSUM"] = read_uint8(buf, 4)

    else:
        raise ValueError(f"Unknown REGISTER: {result['REGISTER']}")

    return result


def parse_telemetry_packet_from_lines(raw_lines: List[str]) -> dict:
    """
    1. 輸入：List[str]，例如 "address[60010100] : [9be005aa]" 這樣的格式，
       假設已經按照 address 升冪排序。
    2. 將每行的 8 字元 hex 拆成 4 bytes，append 到 bytearray。
    3. 呼叫 parse_telemetry_packet(buf) 並回傳結果 dict。
    """
    byte_buffer = bytearray()
    for line in raw_lines:
        hexpart = line.split('[')[-1].split(']')[0].strip()
        w = hexword_to_bytes(hexpart)
        byte_buffer.extend(w)

    expected_len = 4 * len(raw_lines)
    if len(byte_buffer) != expected_len:
        raise ValueError(f"組合後的 byte_buffer 長度 {len(byte_buffer)} != 預期 {expected_len}")

    return parse_telemetry_packet(byte_buffer)

# Test code
if __name__ == "__main__":

    sample_lines = [
        "address[60010100] : [9be005aa]",
        "address[60010104] : [000001b1]",
        "address[60010108] : [000005aa]",
        "address[6001010c] : [000001c5]",
        "address[60010110] : [0000059c]",
        "address[60010114] : [000001aa]",
        "address[60010118] : [00000000]",
        "address[6001011c] : [00000000]",
        "address[60010120] : [00000000]",
        "address[60010124] : [00000000]",
        "address[60010128] : [00000000]",
        "address[6001012c] : [00000cea]",
        "address[60010130] : [0cf313cb]",
        "address[60010134] : [13ad39f4]",
        "address[60010138] : [39e60000]",
        "address[6001013c] : [00000000]",
        "address[60010140] : [00000000]",
        "address[60010144] : [00000000]",
        "address[60010148] : [00000000]",
        "address[6001014c] : [00000000]",
        "address[60010150] : [00000000]",
        "address[60010154] : [00fc0000]",
        "address[60010158] : [00003d4e]",
        "address[6001015c] : [0f4f0f55]",
        "address[60010160] : [0f560f53]",
        "address[60010164] : [ff9f0000]",
        "address[60010168] : [00000b9e]",
        "address[6001016c] : [0b9d3d33]",
        "address[60010170] : [0f4c0f4c]",
        "address[60010174] : [0f4d0f4d]",
        "address[60010178] : [ffaa0000]",
        "address[6001017c] : [00000b9c]",
        "address[60010180] : [0b9c0000]",
        "address[60010184] : [00000000]",
        "address[60010188] : [00000000]",
        "address[6001018c] : [00000000]",
        "address[60010190] : [00060000]",
        "address[60010194] : [00000bcc]",
        "address[60010198] : [0bcc0bb9]",
        "address[6001019c] : [00000000]",
    ]

    # 1) 先用 parse_telemetry_packet_from_lines 取得原始 parsed dict
    parsed = parse_telemetry_packet_from_lines(sample_lines)


    # 3) 建立一個最原始格式的列印函式，跟之前一樣：Key[長度]: 值、或 Key: 值
    def print_simple(parsed_dict: dict):
        for key, val in parsed_dict.items():
            if isinstance(val, list):
                print(f"{key}[{len(val)}]: {val}")
            else:
                print(f"{key}: {val}")

    # 4) 列印結果
    print("\n>>> 解析完成，以下使用拆分後的原始格式列印：\n")
    print_simple(parsed)
