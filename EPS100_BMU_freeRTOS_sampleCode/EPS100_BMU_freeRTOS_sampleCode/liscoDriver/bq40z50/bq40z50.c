/**
 * *****************************************************************************
 * 
 * @file bq40z50.c
 * @brief 
 * @details 
 * @author Wayne Lee
 * @date 2025-09-25
 * @version 0.1
 * 
 * *****************************************************************************
 * @copyright Copyright (c) 2025 Liscotech. All rights reserved.
 * *****************************************************************************
 */

#include "liscoDriver/bq40z50/bq40z50.h"

void getAllBatteryDAStatus2(
    uint8_t bat_stat2_b0[17], 
    uint8_t bat_stat2_b1[17], 
    uint8_t bat_stat2_b2[17], 
    volatile i2c_status_t* statuses
)
{
    if (!bat_stat2_b0 || !bat_stat2_b1 || !bat_stat2_b2 || !statuses) {
        return; // TODO: handle error
    }

    batch_read_i2c_buses(
        BQ40Z50_ADDRESS, 
        DA_STATUS2, 
        bat_stat2_b0, 
        bat_stat2_b1, 
        bat_stat2_b2, 
        17, 
        statuses
    );
}