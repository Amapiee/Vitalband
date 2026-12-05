# VitalBand

> Tài liệu khởi đầu cho quá trình phát triển phần cứng và firmware của VitalBand theo định hướng một thiết bị wearable đeo cổ tay.
>
> **Trạng thái:** đang ở giai đoạn xác định yêu cầu, kiến trúc và prototype. Các thông số linh kiện, giao thức và kích thước trong tài liệu này chưa mặc nhiên là quyết định cuối cùng.

---

## 1. Giới thiệu dự án

VitalBand hướng tới một thiết bị đeo cổ tay có khả năng thu thập dữ liệu vận động và sinh học, xử lý dữ liệu trên thiết bị, lưu trữ khi cần và đồng bộ kết quả với smartphone qua Bluetooth Low Energy (BLE).

Mục tiêu không chỉ là tạo một prototype có thể hoạt động, mà là xây dựng nền tảng có thể phát triển thành sản phẩm đeo được trong thời gian dài. Vì vậy, thiết kế phải cân bằng:

1. **An toàn và độ tin cậy:** kiểm soát nhiệt độ bề mặt, pin, nguồn và lỗi firmware.
2. **Thời lượng pin:** tối ưu dòng tiêu thụ ở từng trạng thái, đặc biệt là khi đo và chờ.
3. **Kích thước và sự thoải mái:** giảm diện tích PCB, số linh kiện và thể tích pin nhưng vẫn bảo đảm hiệu năng RF và cảm biến.
4. **Chất lượng dữ liệu:** thu thập có timestamp, kiểm tra tính hợp lệ và hạn chế mất dữ liệu.
5. **Khả năng mở rộng:** phần mềm module hóa để có thể thay đổi cảm biến, MCU hoặc giao thức khi kiến trúc được chốt.

### 1.1 Phạm vi chức năng đang định hướng

- Thu nhận dữ liệu cảm biến vận động và sinh học từ M2.
- Nhận thông tin pin, sạc và nguồn từ M1.
- Xử lý dữ liệu và ước tính năng lượng tiêu thụ (kcal).
- Quản lý trạng thái hoạt động của toàn thiết bị.
- Điều khiển bật/tắt nguồn M2 thông qua load switch.
- Lưu dữ liệu cảm biến, kết quả xử lý và hàng đợi đồng bộ trong bộ nhớ ngoài.
- Đồng bộ dữ liệu với smartphone qua BLE.
- Có cơ chế xác nhận dữ liệu (ACK) trước khi xóa bản ghi khỏi hàng đợi truyền.

> Các chỉ số sinh học cụ thể, thuật toán kcal, độ chính xác mục tiêu và yêu cầu y tế/chứng nhận chưa được xác định trong phạm vi thông tin hiện có. Không xem các kết quả của prototype là kết quả đo y tế đã được xác nhận.

---

## 2. Trạng thái kiến trúc và các quyết định còn mở

Tài liệu M3 hiện tại mô tả **nRF52840 là MCU trung tâm**.

### 2.1 Phương án khởi đầu được đề xuất

- Lấy **nRF52840 làm ứng viên MCU chính M3** để bắt đầu thiết kế firmware.
- Không thêm STM32 vào sản phẩm ngay từ đầu nếu nRF52840 có thể đảm nhiệm toàn bộ điều phối, BLE và xử lý cần thiết.
- Chỉ thêm STM32 làm MCU phụ khi có yêu cầu rõ ràng, ví dụ M2 cần bộ điều khiển riêng hoặc một nhiệm vụ cảm biến độc lập.

Đây là **đề xuất kỹ thuật**, không phải quyết định đã được nhóm phê duyệt.

### 2.2 Bảng quyết định

| Hạng mục | Trạng thái hiện tại | Ghi chú / việc cần làm |
|---|---|---|
| MCU trung tâm M3 | nRF52840|
| STM32 | Tùy chọn, chưa phải yêu cầu bắt buộc | Chỉ đưa vào khi xác định được nhiệm vụ riêng |
| M1 – Power | Có trong kiến trúc logic | Chốt IC sạc, bảo vệ pin, đo pin và giao tiếp với M3 |
| M2 – Sensor | Có trong kiến trúc logic | Chốt loại cảm biến, MCU (nếu có), tốc độ lấy mẫu và giao thức |
| Giao tiếp M3–M2 | Dự kiến SPI, INT, EN_SENS, RESET tùy chọn | Chốt mức điện áp, tốc độ, framing, timeout và cơ chế lỗi |
| Giao tiếp M3–M1 | Chưa chốt | Cân nhắc I2C, GPIO/ADC hoặc UART theo thiết kế M1 |
| Flash ngoài | Dự kiến SPI NOR 32 MB theo tài liệu hiện tại | Xác minh dung lượng là 32 MB hay 32 Mbit và chọn part cụ thể |
| RTC/Clock | RTC nội MCU hoặc LFXO 32.768 kHz | Chốt sai số timestamp và yêu cầu giữ giờ khi ngủ |
| Anten | Anten 2.4 GHz và matching network hoặc module RF | Chọn theo module/SoC và kiểm tra ảnh hưởng của pin, vỏ, cổ tay |
| UI | Nút nhấn và LED | Chốt số lượng, chức năng và mức tiêu thụ |
| Màn hình | Chưa quyết định | Không giả định có màn hình; có thể hiển thị trên smartphone |
| Pin | Chưa chốt | Chốt kích thước, dung lượng, dòng xả, sạc và bảo vệ |
| Kích thước / trọng lượng | Chưa chốt | Xác định mục tiêu cơ khí trước khi layout PCB |

---

## 3. Kiến trúc hệ thống ở mức khối

```mermaid
flowchart TD
    M1["M1 – Power\nPin / sạc / bảo vệ / trạng thái nguồn"]
    M2["M2 – Sensor\nDữ liệu vận động và sinh học"]
    M3["M3 – Main Controller\nnRF52840 là ứng viên hiện tại"]
    FLASH["SPI NOR Flash ngoài\nDữ liệu / kết quả / hàng đợi"]
    BLE["BLE 2.4 GHz"]
    PHONE["Smartphone\nĐồng bộ / hiển thị lịch sử"]
    LOAD["Load switch\nBật/tắt nguồn M2"]
    UI["UI\nButton / LED"]

    M1 <--> |"Giao tiếp nguồn – TBD"| M3
    M2 <--> |"SPI + INT (dự kiến)"| M3
    M3 <--> |"SPI"| FLASH
    M3 --> LOAD
    LOAD --> M2
    M3 <--> BLE
    BLE <--> PHONE
    UI <--> M3
```

Sơ đồ trên là sơ đồ logic. Nó chưa thể hiện chân kết nối, miền nguồn, mức điện áp, mạch RF, mạch sạc hoặc chi tiết bảo vệ pin.

### 3.1 Trách nhiệm của M3

| Khối | Trách nhiệm |
|---|---|
| MCU | Điều phối hệ thống, FSM, xử lý dữ liệu và quản lý lịch hoạt động |
| BLE/RF | Kết nối smartphone, gửi dữ liệu và nhận ACK |
| Data manager | Kiểm tra, đóng gói, timestamp và phân phối dữ liệu |
| Kcal estimator | Ước tính kcal từ dữ liệu đầu vào; thuật toán sẽ được đặc tả riêng |
| Storage manager | Lưu dữ liệu thô, kết quả và hàng đợi chưa đồng bộ |
| Power manager | Quản lý trạng thái pin, sleep/wakeup và điều khiển M2 |
| M1 interface | Nhận trạng thái pin/sạc/nguồn |
| M2 interface | Nhận dữ liệu cảm biến và gửi lệnh điều khiển |
| UI | Xử lý nút nhấn và điều khiển LED |
| Diagnostics | Log, lỗi, bộ đếm reset và dữ liệu phục vụ kiểm thử |

---

## 4. Luồng hoạt động và FSM

FSM dưới đây là khung đề xuất để bắt đầu firmware. Các điều kiện chuyển trạng thái, timeout và chính sách pin cần được chốt bằng yêu cầu sản phẩm.

```mermaid
stateDiagram-v2
    [*] --> SHIP
    SHIP --> SLEEP: kích hoạt thiết bị
    SLEEP --> READY: nút nhấn / RTC / sự kiện đánh thức
    READY --> MEASUREMENT: bắt đầu phiên đo
    MEASUREMENT --> REST: người dùng nghỉ / tạm dừng
    REST --> MEASUREMENT: tiếp tục vận động
    REST --> TRANSFER: đến thời điểm đồng bộ
    MEASUREMENT --> TRANSFER: kết thúc phiên đo
    TRANSFER --> READY: đồng bộ xong hoặc tạm hoãn
    READY --> SLEEP: không có tác vụ
    MEASUREMENT --> LOW_BATTERY: pin thấp
    REST --> LOW_BATTERY: pin thấp
    TRANSFER --> LOW_BATTERY: pin thấp
    LOW_BATTERY --> SLEEP: lưu dữ liệu an toàn
    LOW_BATTERY --> READY: nguồn phục hồi
    READY --> FAULT: lỗi nghiêm trọng
    MEASUREMENT --> FAULT: lỗi nghiêm trọng
    TRANSFER --> FAULT: lỗi nghiêm trọng
    FAULT --> SLEEP: phục hồi có kiểm soát
```

### 4.1 Ý nghĩa trạng thái

| Trạng thái | Hành vi dự kiến |
|---|---|
| `SHIP` | Trạng thái lưu kho/vận chuyển, hạn chế dòng tiêu thụ tối đa |
| `SLEEP` | Tắt các khối không cần thiết, chờ sự kiện đánh thức |
| `READY` | Thiết bị hoạt động cơ bản, chờ lệnh hoặc phiên đo |
| `MEASUREMENT` | Bật M2, thu thập và xử lý dữ liệu; hạn chế BLE không cần thiết |
| `REST` | Giảm hoạt động thu thập khi người dùng nghỉ; chuẩn bị đồng bộ theo chính sách |
| `TRANSFER` | Kết nối BLE, gửi các bản ghi đang chờ và xử lý ACK |
| `LOW_BATTERY` | Bảo toàn dữ liệu, giảm chức năng và thông báo trạng thái pin thấp |
| `FAULT` | Đưa hệ thống về trạng thái an toàn, ghi mã lỗi nếu còn đủ năng lượng |

**Nguyên tắc:** không thực hiện xử lý nặng trong ISR hoặc callback BLE. ISR/callback chỉ ghi nhận sự kiện và đánh thức tác vụ xử lý tương ứng.

---

## 5. Luồng dữ liệu

1. M2 thu thập dữ liệu cảm biến theo cấu hình.
2. M3 nhận gói dữ liệu qua giao diện đã chọn.
3. `sensor_manager` kiểm tra độ dài, mã loại dữ liệu, sequence, timestamp và checksum/CRC nếu giao thức quy định.
4. Dữ liệu hợp lệ được đưa vào buffer/queue.
5. `data_processor` chuẩn hóa và xử lý dữ liệu.
6. `kcal_estimator` tạo kết quả ước tính theo thuật toán đã được đặc tả.
7. `storage_manager` lưu bản ghi cần giữ lại vào Flash.
8. Khi đến cửa sổ đồng bộ, BLE gửi dữ liệu đang chờ.
9. Chỉ đánh dấu bản ghi đã đồng bộ sau khi nhận ACK phù hợp.

### 5.1 Quy tắc hàng đợi và ACK đề xuất

- Mỗi bản ghi cần có `record_id` hoặc `sequence_number` ổn định.
- ACK phải xác định được bản ghi hoặc phạm vi bản ghi đã nhận.
- Bản ghi chưa ACK không được xóa khỏi hàng đợi.
- Khi mất kết nối, tiếp tục từ bản ghi chưa xác nhận ở lần đồng bộ sau.
- Có giới hạn số lần thử trong một phiên để tránh tiêu thụ pin vô hạn; dữ liệu vẫn được giữ lại khi hết số lần thử.
- Cần có CRC/checksum, version giao thức và giới hạn kích thước gói.
- Cần thiết kế chống ghi lặp và phục hồi sau khi mất nguồn giữa quá trình ghi/xóa.

Định dạng gói, MTU, cơ chế phân mảnh, chính sách retry và mức bảo đảm lưu trữ chưa được chốt.

---

## 6. Kiến trúc firmware đề xuất

### 6.1 Nền tảng phần mềm

Nếu chọn nRF52840 làm MCU chính, nên bắt đầu với **Nordic nRF Connect SDK (NCS) dựa trên Zephyr RTOS**. NCS/Zephyr có hỗ trợ phát triển cho nRF54L Series và nRF52840; cần chọn đúng board target và phiên bản SDK khi tạo project.

### 6.2 Nguyên tắc tổ chức

- **Application layer:** FSM và điều phối use case; không phụ thuộc trực tiếp vào chân GPIO cụ thể.
- **Service layer:** BLE, lưu trữ, nguồn, cảm biến, xử lý dữ liệu.
- **Driver/HAL layer:** lớp truy cập phần cứng và bus.
- **Board/config layer:** pin, clock, overlay và cấu hình riêng cho từng board.
- **Protocol layer:** định nghĩa giao thức M1, M2 và smartphone độc lập với driver.
- **Test layer:** unit test cho FSM, parser, hàng đợi, thuật toán và integration test cho bus/BLE.

Nên dùng event-driven design và queue/workqueue của Zephyr. Ban đầu chỉ tạo số lượng thread tối thiểu; không cần một thread cho mỗi module. Tạo thread riêng khi có yêu cầu rõ ràng về thời gian thực, mức ưu tiên hoặc cách ly tác vụ.

### 6.3 Cấu trúc thư mục gợi ý

```text
VitalBand/
├── README.md
├── docs/
│   ├── product_requirements.md
│   ├── system_architecture.md
│   ├── hardware_architecture.md
│   ├── interface_control_document.md
│   ├── data_protocol.md
│   ├── power_budget.md
│   ├── thermal_validation.md
│   ├── test_plan.md
│   └── decisions/                 # Nhật ký quyết định kiến trúc (ADR)
│
├── firmware/
│   └── vitalband_nrf/
│       ├── CMakeLists.txt
│       ├── prj.conf
│       ├── app.overlay             # DeviceTree overlay, nếu cần
│       ├── boards/
│       │   ├── nRF52840dk_nRF52840_cpuapp.conf
│       │   └── nrf52840dk_nrf52840.conf  # Chỉ giữ nếu còn hỗ trợ board này
│       ├── include/
│       │   ├── app/
│       │   ├── services/
│       │   ├── protocols/
│       │   └── drivers/
│       ├── src/
│       │   ├── main.c
│       │   ├── app/
│       │   │   ├── app_controller.c
│       │   │   ├── app_fsm.c
│       │   │   ├── app_events.c
│       │   │   └── app_config.c
│       │   ├── services/
│       │   │   ├── power_manager.c
│       │   │   ├── sensor_manager.c
│       │   │   ├── data_processor.c
│       │   │   ├── kcal_estimator.c
│       │   │   ├── storage_manager.c
│       │   │   ├── ble_manager.c
│       │   │   └── diagnostics.c
│       │   ├── protocols/
│       │   │   ├── m1_protocol.c
│       │   │   ├── m2_protocol.c
│       │   │   └── phone_protocol.c
│       │   ├── drivers/
│       │   │   ├── m2_spi_driver.c
│       │   │   ├── external_flash.c
│       │   │   ├── load_switch.c
│       │   │   ├── battery_monitor.c
│       │   │   └── ui_driver.c
│       │   └── utils/
│       │       ├── ring_buffer.c
│       │       ├── crc.c
│       │       └── timestamp.c
│       └── tests/
│           ├── unit/
│           └── integration/
│
├── hardware/
│   ├── requirements/
│   ├── schematics/
│   ├── pcb/
│   ├── bom/
│   └── mechanical/
│
└── tools/
    ├── scripts/
    └── test_data/
```

> Không cần tạo toàn bộ file ngay lập tức. Hãy tạo dần theo từng tính năng để tránh nhiều file rỗng và abstraction chưa cần thiết.

### 6.4 Vai trò từng module code

| Module | Chức năng | Không nên làm |
|---|---|---|
| `app_fsm` | Quản lý trạng thái và điều kiện chuyển trạng thái | Không trực tiếp thao tác SPI/GPIO |
| `app_controller` | Nhận event và điều phối service | Không chứa thuật toán cảm biến dài |
| `power_manager` | Chính sách sleep/wakeup, pin thấp, bật/tắt M2 | Không tự đọc thanh ghi phần cứng ở nhiều nơi |
| `sensor_manager` | Quản lý phiên lấy mẫu, buffer và dữ liệu M2 | Không chứa BLE logic |
| `m2_protocol` | Parse/encode gói tin M2, kiểm tra version/CRC/sequence | Không phụ thuộc pin SPI cụ thể |
| `data_processor` | Lọc/chuẩn hóa dữ liệu | Không trực tiếp ghi Flash |
| `kcal_estimator` | Tính kcal từ dữ liệu đã chuẩn hóa | Không tự quản lý lịch đo hoặc BLE |
| `storage_manager` | Lưu/đọc record và trạng thái đồng bộ | Không quyết định khi nào bật BLE |
| `ble_manager` | Advertising, connection, GATT, truyền dữ liệu, ACK | Không tính kcal hoặc điều khiển sensor |
| `m1_protocol` | Đọc/parse thông tin nguồn M1 | Không giả định sẵn giao tiếp khi chưa chốt |
| `diagnostics` | Log sự kiện, mã lỗi, reset reason và số liệu debug | Không log liên tục dữ liệu lớn khi sản phẩm chạy pin |

### 6.5 Luồng event đề xuất

```mermaid
flowchart LR
    ISR["GPIO / sensor IRQ"] --> EVT["Event queue"]
    BLECB["BLE callback"] --> EVT
    RTC["RTC / timer"] --> EVT
    M1EVT["M1 status"] --> EVT
    EVT --> APP["App controller + FSM"]
    APP --> PM["Power manager"]
    APP --> SM["Sensor manager"]
    SM --> DP["Data processor"]
    DP --> KCAL["Kcal estimator"]
    DP --> STORE["Storage manager"]
    KCAL --> STORE
    APP --> BLE["BLE manager"]
    STORE <--> BLE
```

---

## 7. Cấu trúc dữ liệu và API nội bộ

Nên định nghĩa kiểu dữ liệu dùng chung trước khi viết thuật toán. Ví dụ khung (chưa phải giao thức cuối cùng):

```c
/* include/app/vitalband_types.h */
#pragma once

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    VB_STATE_SHIP = 0,
    VB_STATE_SLEEP,
    VB_STATE_READY,
    VB_STATE_MEASUREMENT,
    VB_STATE_REST,
    VB_STATE_TRANSFER,
    VB_STATE_LOW_BATTERY,
    VB_STATE_FAULT
} vb_state_t;

typedef struct {
    uint32_t sequence;
    uint64_t timestamp_ms;
    uint16_t data_type;
    uint16_t payload_length;
    int32_t value[8];       /* placeholder; thay bằng schema cảm biến đã chốt */
    bool is_valid;
} vb_sensor_record_t;

typedef struct {
    uint16_t battery_millivolt;
    int8_t battery_percent; /* -1 nếu chưa có dữ liệu hợp lệ */
    bool is_charging;
    bool is_low_battery;
} vb_power_status_t;

typedef struct {
    uint32_t next_sequence;
} vb_storage_cursor_t;
```

Gợi ý API ở mức service:

```c
int sensor_manager_start(void);
int sensor_manager_stop(void);
int sensor_manager_get_record(vb_sensor_record_t *record);

int storage_manager_append(const vb_sensor_record_t *record);
int storage_manager_get_next_pending(vb_storage_cursor_t *cursor,
                                     vb_sensor_record_t *record);
int storage_manager_mark_acked(uint32_t sequence);

int power_manager_set_m2_enabled(bool enabled);
int power_manager_get_status(vb_power_status_t *status);

int ble_manager_start_transfer(void);
int ble_manager_send_pending_records(void);
```

Các chữ ký API trên nhằm minh họa phân lớp. Khi triển khai cần xác định ownership của buffer, thread-safety, timeout và quy ước mã lỗi.

---

## 8. Quản lý năng lượng

Không nên tối ưu pin chỉ bằng cách chọn MCU có dòng sleep thấp. Cần lập **power budget** cho từng trạng thái và đo dòng thực tế trên prototype.

| Trạng thái | Hoạt động | Hướng tối ưu |
|---|---|---|
| Ship | Tối thiểu hoặc không hoạt động | Shutdown/system-off, giảm dòng rò |
| Sleep | Chờ sự kiện | RTC/interrupt thay cho polling |
| Ready | Chờ lệnh | Giảm clock và tắt ngoại vi không dùng |
| Measurement | Cảm biến + xử lý | Tối ưu tần số lấy mẫu, batch dữ liệu, DMA khi phù hợp |
| Rest | Giảm hoạt động đo | Chuyển sang lịch lấy mẫu thưa hơn nếu yêu cầu cho phép |
| Transfer | BLE + đọc Flash | Gom dữ liệu, truyền theo batch, đóng kết nối khi xong |
| Low battery | Bảo toàn dữ liệu | Hạn chế tác vụ không thiết yếu và tránh vòng retry vô hạn |

Công thức ước tính thời lượng pin sơ bộ:

\[
T_{hours} \approx \frac{C_{battery,mAh}\times \eta}{I_{avg,mA}}
\]

Trong đó `eta` là hệ số dung lượng có thể sử dụng trong điều kiện thiết kế. Giá trị này phải được xác định theo pin, dòng tải, ngưỡng cắt, nhiệt độ và mạch nguồn; không dùng một giá trị giả định làm cam kết thời lượng pin.

### 8.1 Bắt buộc đo

- Dòng khi sleep và khi chờ BLE.
- Dòng trong lúc đo cảm biến.
- Dòng khi xử lý dữ liệu.
- Dòng khi advertising, connected và truyền dữ liệu BLE.
- Dòng đỉnh khi radio phát và khi ngoại vi khởi động.
- Dòng rò qua load switch, IC nguồn, cảm biến và mạch đo pin.
- Dòng standby khi sạc nếu sản phẩm có hỗ trợ trạng thái này.

---

## 9. An toàn nhiệt và độ tin cậy

Nhiệt độ không chỉ phụ thuộc MCU. Cần đánh giá cả radio, LED của cảm biến quang học (nếu dùng), IC nguồn, IC sạc, pin và tổn hao trên PCB.

### 9.1 Nguyên tắc thiết kế

- Đo công suất trung bình và dòng đỉnh của toàn hệ thống.
- Tránh đặt các linh kiện có tổn hao cao tập trung sát vùng tiếp xúc da nếu bố trí cho phép.
- Thiết kế đường nguồn, ground, decoupling và thermal layout theo datasheet/reference design của từng IC.
- Tuân thủ keep-out và hướng dẫn bố trí anten; kiểm tra ảnh hưởng của pin, vỏ và cơ thể người đến RF.
- Bảo vệ pin theo yêu cầu của nhà sản xuất pin và IC sạc.
- Không lấy nhiệt độ junction của MCU làm đại diện duy nhất cho nhiệt độ bề mặt cổ tay.

### 9.2 Kế hoạch kiểm thử nhiệt sơ bộ

1. Đo ở trạng thái sleep/standby.
2. Đo khi sensor chạy ở cấu hình lấy mẫu lớn nhất dự kiến.
3. Đo khi BLE truyền liên tục hoặc ở duty cycle lớn nhất dự kiến.
4. Đo khi sensor và BLE hoạt động đồng thời.
5. Đo khi pin gần ngưỡng thấp.
6. Đánh giá tình huống sạc theo chính sách sử dụng được xác định.
7. Đo nhiệt độ tại bề mặt tiếp xúc da và tại các vùng linh kiện nguồn/pin.
8. Lặp lại ở điều kiện môi trường và cấu hình vỏ đại diện cho sản phẩm.

Giới hạn chấp nhận phải được xác định theo tiêu chuẩn áp dụng, đánh giá rủi ro, vật liệu tiếp xúc và điều kiện sử dụng. README này không đặt một ngưỡng nhiệt tùy ý và không thay thế kiểm định an toàn.

---

## 10. Kiểm thử phần mềm

### 10.1 Unit test ưu tiên

- FSM: chuyển trạng thái hợp lệ/không hợp lệ.
- Protocol parser: gói hợp lệ, sai độ dài, CRC lỗi, version không hỗ trợ.
- Sequence/timestamp: mất gói, gói trùng và timestamp không hợp lệ.
- Storage queue: append, đọc pending, ACK, mất nguồn giữa thao tác.
- Power manager: pin thấp, wakeup và yêu cầu bật/tắt M2.
- Kcal estimator: dữ liệu biên và bộ dữ liệu tham chiếu đã xác định.

### 10.2 Integration test ưu tiên

- M3 giao tiếp với M2 qua bus đã chốt.
- M3 nhận trạng thái nguồn từ M1.
- M3 lưu dữ liệu vào Flash ngoài.
- Smartphone nhận dữ liệu qua BLE và gửi ACK.
- Mất kết nối giữa truyền, reconnect và tiếp tục từ record chưa ACK.
- Sleep/wakeup không làm mất dữ liệu cần giữ.

### 10.3 Hardware validation

- Đo dòng từng trạng thái bằng power analyzer hoặc thiết bị đo phù hợp.
- Đo nhiệt độ bề mặt bằng thermocouple/thermal camera đã hiệu chuẩn phù hợp.
- Kiểm tra tín hiệu SPI/I2C/UART bằng logic analyzer.
- Kiểm tra RF/BLE khi module đặt trong vỏ và đeo trên cổ tay giả lập/điều kiện thử phù hợp.
- Kiểm tra pin, sạc và bảo vệ theo datasheet nhà sản xuất và kế hoạch an toàn.

---

## 11. Quy trình phát triển đề xuất

### Giai đoạn 1 – Chốt yêu cầu

- Xác định chỉ số cần đo và tần số lấy mẫu.
- Xác định đeo liên tục hay chỉ khi tập luyện.
- Chốt mục tiêu thời lượng pin, kích thước, khối lượng và màn hình.
- Chốt smartphone app cần nhận dữ liệu gì.
- Lập power budget sơ bộ và yêu cầu nhiệt.

### Giai đoạn 2 – Chốt kiến trúc

- Quyết định nRF52840 hay nRF52840.
- Quyết định có cần MCU phụ STM32 hay không.
- Chốt M1/M2 interface và protocol.
- Chọn cảm biến, pin, IC nguồn, Flash và phương án anten.

### Giai đoạn 3 – Prototype chức năng

- Khởi tạo project NCS/Zephyr.
- Kiểm tra GPIO, log/debug và BLE mẫu.
- Kết nối thử một cảm biến qua I2C/SPI.
- Thử Flash ngoài, queue và ACK.
- Tạo FSM và power manager phiên bản đầu.

### Giai đoạn 4 – Đo đạc và tối ưu

- Đo dòng theo trạng thái.
- Tối ưu sleep, duty cycle cảm biến và BLE.
- Đo nhiệt trên prototype.
- Đánh giá chất lượng dữ liệu và mất gói.

### Giai đoạn 5 – PCB và cơ khí

- Thiết kế schematic/PCB theo datasheet và reference design.
- Kiểm tra footprint, antenna keep-out, nguồn và test points.
- Thiết kế vỏ và vị trí tiếp xúc cảm biến.
- Lắp prototype đeo tay và thực hiện validation.

Tài liệu tham khảo:

- [nRF54L Series development guide](https://docs.nordicsemi.com/bundle/ncs-latest/page/nrf/app_dev/device_guides/nrf54l/index.html)
- [nRF52840 Product Specification](https://docs.nordicsemi.com/bundle/ps_nRF52840/page/overview.html)
- [nRF52840 DK – Zephyr board documentation](https://docs.zephyrproject.org/latest/boards/nordic/nRF52840dk/doc/index.html)
- [Nordic nRF Connect SDK](https://www.nordicsemi.com/Products/Development-tools/nRF-Connect-SDK)

- Nordic Semiconductor, [nRF52840 Product Specification](https://docs.nordicsemi.com/bundle/ps_nRF52840/page/overview.html).
- Nordic Semiconductor, [Developing with nRF54L Series](https://docs.nordicsemi.com/bundle/ncs-latest/page/nrf/app_dev/device_guides/nrf54l/index.html).
- Zephyr Project, [nRF52840 DK board documentation](https://docs.zephyrproject.org/latest/boards/nordic/nRF52840dk/doc/index.html).
- STMicroelectronics, [STM32U0 Series](https://www.st.com/en/microcontrollers-microprocessors/stm32u0-series.html).
- STMicroelectronics, [STM32U083xC datasheet](https://www.st.com/resource/en/datasheet/stm32u083cc.pdf).

---

**Nguyên tắc xuyên suốt:** ưu tiên một kiến trúc đơn giản, đo được và kiểm chứng được. Chỉ thêm MCU, cảm biến hoặc tính năng khi có yêu cầu cụ thể chứng minh rằng chúng cần thiết cho sản phẩm.
