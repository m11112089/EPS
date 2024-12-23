# TOC
<!--toc:start-->
- [TOC](#toc)
  - [Hardware & Software](#hardware-and-software)
  - [Setting & Calibration](#setting-and-calibration)
<!--toc:end-->
---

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
into the field *Applied Cell 1 Voltage*
- Measure the voltage of the battery pack by the multimeter and enter the value
into the field *Applied Pack Voltage*
- Use a digital power supply to set the voltage as *1V* and current as
*500mA* to input current into *CN10*, and then enter the value 500 into
the field *Applied Current.*


⚠️**NOTE**
>The voltage 15V in the power supply is an approximate value. The rule of
thumb is to larger than the voltage of the battery pack.
