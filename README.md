# Liscotech-EPS
#### This is a Repository of Liscotech Electric Power System (EPS) firmware. 
The repository includes the firmwares of the power distribution unit (PDU), power conditioning unit (PCU), battery management unit (BMU) and other utilities for the launchpad of ESP430FR5994.

## Read before Using this Repository

1. Do not push your codes on the "main" branch neither in your local repository or in this repository.
2. There is a bracnh for the project developmenet "dev".
3. Please create your own developing branch and store your codes.
4. The recommended naming of your own branch is "dev_xxx", where xxx is your name.
5. When you push your code to this repository, please check your own branch and the public branch "dev" share the same base.
6. If the base is not the same, please rebase your own branch first.

```shell
    # make sure that your current branch is your own branch 
    git rebase dev
```

7. Always use "pull request" to update the public branch "dev".


<!-- TABLE OF CONTENTS -->
<details>
  <summary>Table of Contents</summary>
  <ol>
    <li>
      <a href="#Read-before-Using-this-Repository">Read before Using this Repository</a>
    </li>
    <li>
      <a href="#Current-Action-Item-(Update:-2024.07.26)">Current Action Item (Update: 2024.07.26)</a>
      <ul>
        <li><a href="#Telecommand-List">Telecommand List</a></li>
        <li><a href="#implementation">Implementation</a></li>
        <li><a href="#reference-data-set">Reference Data Set</a></li>
      </ul>
    </li>
    <li><a href="#contact">Contact</a></li>
    <li><a href="#reference">Reference</a></li>
  </ol>
</details>


## Current Action Item (Update: 2024.07.26)

### Telecommand List 

| Code | Operation | Description                                  | Developer | Status    |
|------|-----------|----------------------------------------------|-----------|-----------|
| 0xA1 |   Write   | Reboot the EPS100 module.                    | Henry     | Verifying |
| 0xB0 |   Write   | Clear statistics.                            |           |           |
| 0xB1 |   Write   | Resotre to default configuration.            |           |           |
| 0xC1 |   Write   | Switch target header.                        |           |           |
| 0xC3 |   Write   | Switch target input channel.                 |           |           |
| 0xC4 |   Write   | Switch all output channels.                  | Ben       | Working   |
| 0xC5 |   Write   | Switch target output channel.                |           |           |
| 0xD0 |   Write   | Set SOH time interval.                       |           |           |
| 0xD1 |   Write   | Set heater configuration.                    |           |           |
| 0xD2 |   Write   | Set operation modes.                         |           |           |
| 0xD3 |   Write   | Set power source and charging configuration. |           |           |
| 0xE0 |   Read    | Request analog housekeeping.                 | Ben       | Debugging |
| 0xE1 |   Read    | Request digital housekeeping.                | Ben       | Working   |
| 0xE2 |   Read    | Request EPS100 configuration.                | Ben       | Working   |
| 0xE3 |   Read    | Request EPS100 version.                      | Ben       | Working   |

<p align="right">(<a href="#Liscotech-EPS">Back to Top</a>)</p>


## Debug Mode
For debugging purposes, we have defined the PDU's debug physical interface as CN59.

For debugging purposes, we have defined the PCU's debug physical interface as CN47.

For debugging purposes, we have defined the BMU's debug physical interface as CN46.

**Note**: If you do not need debugging, it is recommended to disable debug output to save power. To do this, set `DISPLAY_DEBUG_INFO` to 0 in the `global.h` file.
## Reference
TBA

<p align="right">(<a href="#Liscotech-EPS">Back to Top</a>)</p>

## Contact
Wayne (Ming-Wei) Lee, waynelee@liscotech.com

<p align="right">(<a href="#two-stage-kalman-filter-with-imu">back to top</a>)</p>

