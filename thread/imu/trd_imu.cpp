/**
 * @file trd_imu.cpp
 * @author qingyu
 * @brief IMU 线程 — 启动 imu 模块（采集、加热控温、姿态解算）
 * @version 0.2
 * @date 2026-10-19
 *
 * @copyright Copyright (c) 2026
 *
 */

#pragma message "Compiling Thread/Imu"

#include "imu.hpp"
#include "icm42688p.hpp"
#include "Init_entry.hpp"

#include <zephyr/devicetree.h>
#include <zephyr/drivers/spi.h>

namespace thread::imu {

static const struct spi_dt_spec imu_spi_ = SPI_DT_SPEC_GET(
    DT_ALIAS(imu_spi), SPI_WORD_SET(8) | SPI_TRANSFER_MSB | SPI_MODE_CPOL | SPI_MODE_CPHA);

static icm42688p::Icm42688p imu_dev_ = icm42688p::Icm42688p::Builder()
                                           .Spi(&imu_spi_)
                                           .AccelOdr(icm42688p::Odr::Hz1600)
                                           .GyroOdr(icm42688p::Odr::Hz1600)
                                           .Build();

static ::imu::ImuManager imu_ {};

bool thread_init()
{
    imu_.SetSource(&imu_dev_);
    return imu_.Init(::imu::ImuStartMode::Normal, ImuOffsetData{}, alg::attitude::QuaternionEkf::Config{}, heater::Config{});
}

bool thread_start()
{
    return imu_.Start(ThreadPrio::High);
}

REGISTER_INIT(thread_init, EarlyInit, High, HaltOnFail, nullptr, "imu_init");
REGISTER_THREAD(thread_start, EarlyThread, HaltOnFail, "imu_start");

} // namespace thread::imu
