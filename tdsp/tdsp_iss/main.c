#include <stdio.h>
#include <stdint.h>
#include <xtensa/hal.h>
#include "tdsp_model_wrapper.h"
#include "imu_test_data.h"          /* IMU_N, imu_gx[] ... imu_t[] aus MATLAB */
volatile uint32_t res_avg, res_max_audio, res_max_imu, res_k_imu;
volatile uint32_t imu_cyc[IMU_N];          /* jeder IMU-Tick einzeln */

#define SPI 960                     /* Samples pro IMU-Update (48 kHz / 50 Hz) */

int main(void)
{
    uint64_t sum = 0; uint32_t cnt = 0, max_audio = 0, max_imu = 0, k_imu = 0;
    uint32_t lcg = 12345;
    tdsp_model_wrapper_initialize();
    tdsp_model_wrapper_U.data_container.channel_select = 0;

    for (uint32_t k = 0; k < IMU_N * SPI; k++) {
        int imu_tick = (k % SPI == 0);
        if (imu_tick) {
            uint32_t i = k / SPI;
            tdsp_data_container *c = &tdsp_model_wrapper_U.data_container;
            c->imu_x_gyro = imu_gx[i]; c->imu_y_gyro = imu_gy[i]; c->imu_z_gyro = imu_gz[i];
            c->imu_x_acc  = imu_ax[i]; c->imu_y_acc  = imu_ay[i]; c->imu_z_acc  = imu_az[i];
            c->imu_time_us = imu_t[i];
        }
        lcg = lcg * 1103515245u + 12345u;
        tdsp_model_wrapper_U.audio_in = (int16_T)((int32_t)(lcg >> 16) % 7000);

        uint32_t t0 = xthal_get_ccount();
        tdsp_model_wrapper_step();
        uint32_t dt = xthal_get_ccount() - t0;

        if (imu_tick) { imu_cyc[k / SPI] = dt; if (dt > max_imu) { max_imu = dt; k_imu = k / SPI; } }
        else { sum += dt; cnt++; if (dt > max_audio) max_audio = dt; }
    }
    res_avg = (uint32_t)(sum / cnt); res_max_audio = max_audio;
    res_max_imu = max_imu; res_k_imu = k_imu;
    return 0;
}
