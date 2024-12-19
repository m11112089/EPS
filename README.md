# Liscotech-EPS
#### This is a Repository of Liscotech Electric Power System (EPS) firmware. 
The repository includes the firmwares of the power distribution unit (PDU), power conditioning unit (PCU), battery management unit (BMU) and other utilities for the launchpad of ESP430FR5994.

<!-- TABLE OF CONTENTS -->
<details>
  <summary>Table of Contents</summary>
  <ol>
    <li>
      <a href="#read-before-using-this-repository">Read before Using this Repository</a>
    </li>
    <li>
      <a href="#current-action-item-update-2024-11-18">Current Action Item (update 2024-11-18)</a>
      <ul>
        <!-- <li><a href="#telecommand-list">Telecommand List</a></li> -->
        <!-- <li><a href="#implementation">Implementation</a></li> -->
        <!-- <li><a href="#reference-data-set">Reference Data Set</a></li> -->
      </ul>
    </li>
    <li>
      <a href="#debug-mode">Debug Mode</a>
    </li>
    <li>
      <a href="#hardware-issues-sort-by-discovery-time">Hardware Issues (sort by discovery time)</a>
    </li>
    <li><a href="#reference">Reference</a></li>
    <li><a href="#contact">Contact</a></li>
  </ol>
</details>


## Read before Using this Repository

1. Do not push your codes on the "main" branch neither in your local repository or in this repository.
2. There is a branch for the project developmenet "dev_NCKU".
3. Please create your own developing branch and store your codes.
4. The recommended naming of your own branch is "dev_xxx", where xxx is your name.
5. When you push your code to this repository, please check your own branch and the public branch "dev_NCKU" share the same base.
6. If the base is not the same, please rebase your own branch first.
7. When developing a new feature for this EPS project, it is recommended to create a new branch for this feature only.
8. Once the branch of developing the new feature is approved after the pull request, it is recommend to delete this branch to make the repository clear.
9. It is permitted for a user to own his/her dev_xxx branch in this repository to keep the simplicity.

```shell
    # make sure that your current branch is your own branch 
    git rebase dev_xxx
```

10. Always use "pull request" to update the public branch "dev_NCKU".

## Current Action Item (update 2024-11-18)

### Telecommand List 

| Code | Operation | Description                                  | Developer | Status    |
|------|-----------|----------------------------------------------|-----------|-----------|
| 0xA1 |   Write   | Reboot the EPS100 module.                    | Wayne     | Working   |
| 0xB0 |   Write   | Clear statistics.                            | Wayne     | Working   |
| 0xB1 |   Write   | Restore to default configuration.            | Wayne     | Working   |
| 0xC1 |   Write   | Switch target heater.                        | Henry     | Working   |
| 0xC3 |   Write   | Switch target input channel.                 | Wayne     | Working   |
| 0xC4 |   Write   | Switch all output channels.                  | Ben       | Working   |
| 0xC5 |   Write   | Switch target output channel.                | Wayne     | Working   |
| 0xD0 |   Write   | Set SOH time interval.                       |           |           |
| 0xD1 |   Write   | Set heater configuration.                    | Henry     | Working   |
| 0xD2 |   Write   | Set operation modes.                         |           |           |
| 0xD3 |   Write   | Set power source and charging configuration. |           |           |
| 0xE0 |   Read    | Request analog housekeeping.                 | Ben       | Working   |
| 0xE1 |   Read    | Request digital housekeeping.                | Ben       | Working   |
| 0xE2 |   Read    | Request EPS100 configuration.                | Ben       | Working   |
| 0xE3 |   Read    | Request EPS100 version.                      | Ben       | Working   |

<p align="right">(<a href="#liscotech-eps">Back to Top</a>)</p>

## Debug Mode

For debugging purposes, we have defined the PDU's debug physical interface as CN59.

For debugging purposes, we have defined the PCU's debug physical interface as CN19.

For debugging purposes, we have defined the BMU's debug physical interface as CN46.

**Note**: If you do not need debugging, it is recommended to disable debug output to save power. To do this, set `DISPLAY_DEBUG_INFO` to 0 in the `global.h` file.

<p align="right">(<a href="#liscotech-eps">Back to Top</a>)</p>

## Hardware Issues (sort by discovery time)

1. (Solved) PDU - R728 is not mounted.
2. (Solved) PDU - D42 is not mounted.
3. (Solved) BMU - U23 is not connected.
4. (Solved) PCU - Change the connection in Q3.
5. (Solved) PDU - CN33 does not connect to the ground.
6. (Solved) PDU - U10 and U12 (R739, R743) should be modified to avoid from ADC saturation.
7. (Solved) PCU - The voltage difference between S1 and G1 in Q9 is too large, resulting in the malfunction of RBF and the deployment switch.
8. (Solved) PCU - U3 (step-down converter) is not closed under RBF and the deployment switch.
  
<p align="right">(<a href="#liscotech-eps">Back to Top</a>)</p>

## Document
- [Google Drive](https://drive.google.com/drive/folders/1nGYAt0ItfUF2rDQtmiQxui224ovhyRQR)
  - PPT & tutorial
    - BQ40Z50 (BPU setting tutorial)
    - WatchDog
    - 20241030InternalMeeting (SOH philosophy of design)
  - L-EPS-MSP430_VB_sch_Debug_0923
  - i2c_protocol
  - datasheet
  - developer_guide
  - OBC_COMMAND2
  - L-EPS-MSP430_VB_Brd-pdf


## [Gantt Charts](http://svr.lisco:8083/gantt-charts/)
## Reference

EPS100-PDU function API: https://eps.ereshkigal0137.synology.me:3559 (ACC: eps100; PAS: 42611783)

<p align="right">(<a href="#liscotech-eps">Back to Top</a>)</p>

## Contact
Wayne (Ming-Wei) Lee, waynelee@liscotech.com

Keven Chung, kevinchung@liscotech.com

Henry Chang, henry012211@gmail.com

<p align="right">(<a href="#liscotech-eps">Back to top</a>)</p>

