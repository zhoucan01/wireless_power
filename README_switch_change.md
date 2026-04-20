# `switch_change()` README

## 1. 位置与作用

- 函数位置: `MDK-ARM/Super_Cap.c` (`switch_change(void)`).
- 调用位置: `cap_main()` 主循环中，每次循环调用一次，循环末尾有 `HAL_Delay(1)`，等效约 1 ms 调度。
- 核心目的: 在超级电容通道与无线充电通道之间切换，并在切换时完成:
  - 关断 PWM/定时器
  - 两路 MOS 断开死区
  - 目标通道 MOS 导通
  - PID/软启动初始化
  - 重新启动 PWM/定时器

## 2. 涉及的硬件与模式

- `PB10`: 超电通道 MOS 控制脚
- `PB11`: 无线通道 MOS 控制脚
- `mode.from`:
  - `FROM_SC`: 超电模式
  - `FROM_WL`: 无线模式

## 3. 关键状态变量

- 切换与模式:
  - `switch_flag` / `last_switch_flag`
  - `mode.from`
- 无线充电开关判定:
  - `if_wire_over` (无线是否已完成一轮)
  - `if_allow_to_wire` (是否允许再次进入无线)
  - `if_wire_cant` (无线失败锁存标志)
- 软启动:
  - `control.wireless_power_set`
  - `wl_softstart_active`
  - `wl_softstart_tick`
  - 参数:
    - `WL_SOFTSTART_START_POWER = 10.0f`
    - `WL_SOFTSTART_TARGET_POWER = 50.0f`
    - `WL_SOFTSTART_STEP_POWER = 1.0f`
    - `WL_SOFTSTART_STEP_MS = 5`
- 保护屏蔽:
  - `switch_shield_cnt = 100` (切换后保护屏蔽计数)

## 4. 执行流程

### 4.1 上位机功率策略

- 若 `Rx_data.If_ready_to_wireless == 1`，则超电功率设定降为 `rx_power_set / 2`。
- 否则 `control.power_set = rx_power_set`。

### 4.2 无线允许窗口管理

- 当 `mode.from == FROM_WL && mode.cap_percent > 98`，置 `if_wire_over = 1`。
- 当 `if_wire_over == 1 && mode.cap_percent < 70`，置 `if_allow_to_wire = 1`。

这两步用于抑制频繁来回切换。

### 4.3 模式切换条件

- `SC -> WL` 条件:
  - `wire_v.output > 34`
  - `switch_flag == 0`
  - `if_allow_to_wire == 1`
  - `if_wire_cant == 0`
  - `mode.cap == CAP_IN`
- `WL -> SC` 条件:
  - `switch_flag == 1`
  - 且满足 `(wire_v.output < 15.0 || mode.cap_percent > 95 || if_wire_cant == 1)`

### 4.4 切换动作（两方向相同框架）

1. `HAL_TIM_Base_Stop_IT(&htim6)` 停控制中断。
2. `HAL_HRTIM_WaveformOutputStop(...)` 停 PWM 输出。
3. `PB10/PB11` 全部拉低。
4. `HAL_Delay(10)` 死区等待。
5. 更新 `mode.from` 与切换标志。

### 4.5 边沿初始化 (`switch_flag != last_switch_flag`)

- 若目标是无线 (`switch_flag == 1`):
  - `control.wireless_power_set = 10W`
  - 开启 `wl_softstart_active`
- 若目标是超电:
  - `control.wireless_power_set = 50W`
  - 关闭 `wl_softstart_active`
- 同时重置:
  - `wireless_state = wireless_high`
  - `wireless_state_reset = 0`
  - `wireless_high_time = 0`
  - `switch_shield_cnt = 100`

### 4.6 MOS 导通与控制重启

- 读取 `PB10/PB11`。
- 仅当检测到两路都为低时:
  - 若 `FROM_WL`: 拉高 `PB11`，延时 5 ms
  - 若 `FROM_SC`: 拉高 `PB10`，延时 5 ms
  - 调用 `reset_pid_controllers()`
  - 若 `FROM_WL`，额外执行:
    - `adc_calc()`
    - `prime_wireless_power_pid(control.wireless_power_set)`
  - 启动 `HRTIM` 输出与 `TIM6` 中断。

## 5. 无线模式下的功率控制逻辑

在 `mode.from == FROM_WL` 下:

1. 先执行软启动:
  - 每 `5 ms` 增加 `1 W`
  - 从 `10 W` 拉升到 `50 W`
2. 仅当软启动结束 (`wl_softstart_active == 0`) 时，才执行原有动态调功率逻辑:
  - 满足条件时 `+10 W`（上探）
  - 低压时 `-10 W`（回退）
  - `wireless_high_time` 定时后允许下一轮上探

这样避免了软启动与动态调功率在同一时段叠加。

## 6. 无线失败判据

- 在无线模式下，若:
  - `power.wire_v < 19.0`
  - 且 `control.wireless_power_set == 50`
- 则置 `if_wire_cant = 1`，记录低压信息并触发后续回退条件。

## 7. 维护建议

- 若要调整切换稳定性，优先改以下参数:
  - `WL_SOFTSTART_*` 四个软启动参数
  - `SC->WL` 条件中的 `wire_v.output > 34`
  - `WL->SC` 条件中的 `wire_v.output < 15`
  - 无线失败判据中的 `<19V` 及触发时序
- 修改任何阈值后，建议同时抓取:
  - `wire_v`
  - `dcdc_c`
  - `wireless_power_set`
  - `if_wire_cant`
  进行切换瞬态回归验证。
