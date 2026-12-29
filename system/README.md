# system/

- `kernel.config`, `busybox.config`: file cấu hình đã dùng để build
- `build.sh`: tải, build kernel và BusyBox, đóng gói initramfs
- `init`: script khởi động trong máy ảo
- `run.sh`: chạy QEMU với `-device edu`

Mã nguồn tải về và file build ra để trong `system/build/`. Git bỏ qua thư mục này.
