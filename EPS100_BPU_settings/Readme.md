
- [TOC](#toc)
- [If you want to use this BPU board, please follow the Phase 2.](#if-you-want-to-use-this-bpu-board--please-follow-the-phase-2)
- [Phase 1](#phase-1)
  * [Hardware and Software](#hardware-and-software)
    + [Hardware](#hardware)
    + [Software](#software)
  * [Setting and Calibration](#setting-and-calibration)
    + [Setting](#setting)
    + [Calibration](#calibration)
- [Phase 2](#phase-2)
  * [Hardware and Software](#hardware-and-software-1)
    + [Hardware](#hardware-1)
    + [Software](#software-1)
  * [Setting and Calibration](#setting-and-calibration-1)
---
# If you want to use this BPU board, please follow the Phase 2.

# Phase 1
Phase 1 is the initial setup phase for the BPU board.

The file 2024-12-18-BQ40Z50.gg.csv was created by an unknown source.

In this phase, you can only charge and discharge the battery pack. Features such as SOC (State of Charge), SOH (State of Health), etc., are not available. Because the learning cycle has not been completed, and the BQ40Z50R5 settings are not yet finalized.

## Hardware and Software

### Hardware

1. TI EV2400 HPA500
2. BPU board
3. Battery pack

### Software

1. Battery Management Studio 1.3.125. [Download](https://www.ti.com/tool/BQSTUDIO)
2. BQ40Z50R5 firmware bundle. [Download](https://www.ti.com/tool/BQ40Z50-DEVICE-FW)
3. 2024-12-18-BQ40Z50.gg.csv

## Setting and Calibration

### Setting

1. Make sure the *SMBUS* protocol between EVP2400 and BPU is initialized by
checking if the green arrows show up (Figure 1).

2. Make sure the BQ40Z50R5 is detected (Figure 1).

3. Go to *Data Memory* section(Figure 2):
  3.1. Click *import* button.
  3.2. Choose *2024-12-18-BQ40Z50.gg*
  3.3. Click *Write all* button.


⚠️**NOTE**
> - If the green arrows do not exit, check if *CN8* is connected to EVP2400.
> - If the firmware is not BQ40Z50R5, then we do need to update the firmware.
>   - Go to Firmware tab.
>   - In the section *F/W Programming*, click *browse* button.
>   - Choose [C:\ti\bq40z50FirmwareBundle-5.03\bq40z50R5_v5_03_build_88.srec]
>   - Click *Program* button.

![Figure 1](./img/BQ40Z50_img1.png "Figure 1.") Figure 1
![Figure 2](./img/BQ40Z50_img2.png "Figure 2.") Figure 2

### Calibration

1. Go to Calibration tab.

- Measure the voltage of the first cell by the multimeter and enter the value
into the field `Applied Cell 1 Voltage`

- Measure the voltage of the battery pack by the multimeter and enter the value
into the field `Applied Pack Voltage`

- Use an electronic load to apply a 1.5 A load current and input this into the `Calibrated Current` field.

⚠️**NOTE**
>The voltage 15V in the power supply is an approximate value. The rule of
thumb is to larger than the voltage of the battery pack.




⚠️**NOTE**
>The voltage 15V in the power supply is an approximate value. The rule of
thumb is to larger than the voltage of the battery pack.



# Phase 2

Phase 2 is used to set up the BPU board with a completed learning cycle.

The gold.srec file is created after the learning cycle has been successfully completed with the battery pack.

In this phase, SOC, SOH, and full battery monitoring functionality are available.

📌 Note: To perform a learning cycle, refer to the [TI 电量计应用指导](https://e2echina.ti.com/cfs-file/__key/communityserver-discussions-components-files/24/zhcaaf7_3575CF91A18B945E28750763FC5B_.pdf) document.



## Hardware and Software

### Hardware

1. TI EV2400 HPA500
2. BPU board
3. Battery pack

### Software

1. gold.srec

## Setting and Calibration
1. Firmware >> Firmware Update >> F/W Programming >> Browse >> gold.srec
2. Program
![Figure 1](./img/BQ40Z50_img3.png "Figure 3.") Figure 3


3. Check the following items
- [ ] check charge(16.8 V 1A) and discharge(1.5A), current and voltage
- [ ] check the SOC and SOH
- [ ] check the DSG and CHG FETs (Bit Register >> Operation Status A (low) >> DSG and CHG bits)
if not be set high, please using Command >> CHG_FET_TOGGLE and DSG_FET_TOGGLE to set them.

> P.S. We do not yet understand why the gold.srec works well with new (green) battery packs but not with older (orange) ones.
If you are using an old battery pack, please perform voltage and current calibration as described in Phase 1 → Setting and Calibration → Calibration.


