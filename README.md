# Linux tối giản trên QEMU và driver cho thiết bị PCI ảo `edu`

Dự án gồm một hệ thống Linux tối giản tự build chạy trên QEMU, driver cho thiết bị PCI ảo
`edu` (ngắt, DMA) và ứng dụng dùng driver đó.

## Cấu trúc thư mục

| Thư mục | Nội dung |
|---|---|
| `include/` | `edu_ioctl.h`: các lệnh dùng chung giữa driver và ứng dụng |
| `driver/` | Kernel module: PCI, DMA, ngắt, sysfs |
| `system/` | Cấu hình kernel, BusyBox, script build và chạy QEMU |
| `app/` | Ứng dụng dòng lệnh, đo mức dùng CPU |
| `tests/` | Test nhiều tiến trình, test lỗi |
| `docs/` | Tài liệu của dự án |

Mỗi thư mục có một `README.md` ghi các file dự kiến.

## Các nhánh

`main` chỉ chứa code đã chạy được. Mỗi phần việc làm trên một nhánh riêng, merge theo thứ tự gợi ý:

| Thứ tự | Nhánh | Nội dung | Cần có trước |
|---|---|---|---|
| 1 | `feature/ioctl-header` | `edu_ioctl.h` | |
| 2 | `feature/driver-core` | PCI, `/dev/edu0` | 1 |
| 3 | `feature/system` | Kernel, BusyBox, script chạy QEMU | |
| 4 | `feature/irq` | Ngắt, wait queue, tính giai thừa | 2 |
| 5 | `feature/dma` | DMA cho `read`/`write` | 4 |
| 6 | `feature/app` | Ứng dụng dòng lệnh, đo CPU | 1 (viết), 5 (chạy thật) |
| 7 | `feature/sysfs` | Thông số qua sysfs | 2 |
| 8 | `feature/tests` | Test nhiều tiến trình, test lỗi | 5 |

`feature/system` không phụ thuộc nhánh nào, xong lúc nào merge lúc đó.

## Quy trình làm việc

Bắt đầu một phần việc:

```bash
git switch main
git pull
git switch -c feature/irq        # đổi thành tên nhánh của mình
```

Lưu và đẩy code lên:

```bash
git add driver/edu_irq.c         # chỉ add file mình sửa
git commit -m "driver: xử lý ngắt giai thừa"
git push -u origin feature/irq
```

Trước khi merge, cập nhật `main` vào nhánh của mình, sửa conflict nếu có và chạy lại:

```bash
git fetch origin
git merge origin/main
git push
```

Sau đó tạo Pull Request (GitLab gọi là Merge Request) vào `main` và nhờ người khác review.

## Quy ước

- Không commit thẳng lên `main`.
- Không commit mã nguồn kernel, BusyBox hay file build ra. `.gitignore` đã chặn các loại thường gặp.
- Muốn đổi `edu_ioctl.h` thì thống nhất trước khi sửa, vì cả driver lẫn ứng dụng đều dùng file này.
- Chỉ nạp module trong QEMU, không nạp trên máy thật.
