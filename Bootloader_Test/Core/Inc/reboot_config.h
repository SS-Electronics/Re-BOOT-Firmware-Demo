/*
 * reboot_config.h
 *
 *  Created on: Mar 14, 2026
 *      Author: subhajitroy005
 */

#ifndef INC_REBOOT_CONFIG_H_
#define INC_REBOOT_CONFIG_H_


#define BL_INTERFACE_UART		1
#define BL_INTERFACE_CAN		2
#define BL_INTERFACE_TCP		3

#define BOOT_INTERFACE BL_INTERFACE_UART


#define UART_RX_BUFFER_SIZE	512
#define CAN_RX_BUFFER_SIZE	512

#define APP_START_ADDRESS	(0x08008000U)
#define FLASH_SECTOR_SIZE 	(256)
#define COMM_SEGMENT_SIZE 	(8)

#define BL_NODE_NUMBER		(0)

#endif /* INC_REBOOT_CONFIG_H_ */
