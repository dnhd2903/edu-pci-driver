/* SPDX-License-Identifier: GPL-2.0 */
/*
 * edu_ioctl.h - interface between the edu driver and applications.
 *
 * Included by both the driver and the applications. Tell the whole team
 * before changing it.
 *
 * Behavior of /dev/edu0:
 *  - write() copies data from the application to the device buffer using DMA.
 *  - read() copies data from the device buffer to the application using DMA.
 *  - Both always start at the beginning of the buffer and ignore the file
 *    offset. read() therefore never reports end of file, and
 *    "cat /dev/edu0" loops forever.
 *  - A single transfer is at most EDU_BUF_SIZE bytes; longer ones fail with
 *    EINVAL.
 *  - ioctl commands not defined here fail with ENOTTY.
 */
#ifndef EDU_IOCTL_H
#define EDU_IOCTL_H

#include <linux/ioctl.h>
#include <linux/types.h>

#define EDU_DEV_PATH "/dev/edu0"

/*
 * The device buffer is 4096 bytes, but QEMU 6.2 (Ubuntu 22.04) aborts with
 * "DMA range out of bounds" when a transfer reaches the end of the buffer.
 */
#define EDU_BUF_SIZE 2048

/* 12! is the largest factorial that fits in 32 bits. */
#define EDU_FACT_MAX 12

struct edu_info {
	__u32 id;		/* out: device ID register (0x010000ed) */
	__u32 buf_size;		/* out: EDU_BUF_SIZE of the running driver */
};

struct edu_fact {
	__u32 n;		/* in: 0..EDU_FACT_MAX, larger fails with EINVAL */
	__u32 result;		/* out: n! */
};

/*
 * How the driver waits for DMA to finish in read() and write(). Stored per
 * open(), so processes do not affect each other.
 */
#define EDU_WAIT_IRQ	0	/* default: sleep until the interrupt */
#define EDU_WAIT_POLL	1	/* read the register repeatedly until done */

#define EDU_IOC_MAGIC	0xED

/* Get device information. */
#define EDU_IOC_GET_INFO	_IOR(EDU_IOC_MAGIC, 1, struct edu_info)
/* Compute n!. */
#define EDU_IOC_FACT		_IOWR(EDU_IOC_MAGIC, 2, struct edu_fact)
/* Set the wait mode. Takes a pointer to __u32; other values fail with EINVAL. */
#define EDU_IOC_SET_WAIT	_IOW(EDU_IOC_MAGIC, 3, __u32)

#endif /* EDU_IOCTL_H */
