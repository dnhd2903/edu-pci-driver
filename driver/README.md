# driver/

Mỗi người viết trong file riêng để ít bị conflict.

| File dự kiến | Nội dung |
|---|---|
| `Makefile` | Build module |
| `edu.h` | Khai báo dùng chung trong driver |
| `edu_main.c` | PCI, `/dev/edu0`, `read`/`write`/`ioctl` |
| `edu_dma.c` | Truyền dữ liệu bằng DMA |
| `edu_irq.c` | Xử lý ngắt, wait queue, tính giai thừa |
| `edu_sysfs.c` | Thông số qua sysfs |
