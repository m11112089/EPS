# tctm/plotter.py

import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation

class LivePlotter:
    """
    負責即時繪圖，持續讀取 DataParser.data_store 中的最新資料並更新顯示。
    """
    def __init__(self, data_parser, max_points: int = 4000):
        """
        :param data_parser: 一個 DataParser instance，內部含 data_store
        :param max_points: 最多顯示的點數 (x 軸長度)
        """
        self.data_parser = data_parser
        self.max_points = max_points

    def start(self):
        """
        啟動即時繪圖 loop (blocking)。
        """
        # 產生 4x4 的 subplots (假設最多 16 個 channel)
        fig, axs = plt.subplots(4, 4, figsize=(15, 10))
        axs = axs.flatten()

        def update(frame):
            for ax, (key, values) in zip(axs, self.data_parser.data_store.items()):
                ax.clear()
                ax.set_title(key)
                ax.set_xlim(0, self.max_points)
                # 根據名稱調整 Y 範圍
                # if "VSNS" in key:
                #     ax.set_ylim(0, 17000)
                # elif "ISNS" in key:
                #     ax.set_ylim(-100, 1000)
                # elif "TEMP" in key:
                #     ax.set_ylim(2900, 3700)
                # else:
                #     ax.set_ylim(-100, 1500)

                if not values:
                    continue

                # 如果 multi-channel
                if isinstance(values[0], list):
                    num_ch = len(values[0])
                    for ch in range(num_ch):
                        ch_data = [sample[ch] for sample in values]
                        xdata = list(range(len(ch_data)))
                        ax.plot(xdata, ch_data, label=f"Ch{ch}")
                else:
                    xdata = list(range(len(values)))
                    ax.plot(xdata, values, label=key)

                ax.legend()

        ani = FuncAnimation(fig, update, interval=100)
        plt.tight_layout()
        plt.show()
