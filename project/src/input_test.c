#include "at32f403a_407_wk_config.h"
#include "wk_acc.h"
#include "wk_adc.h"
#include "wk_debug.h"
#include "wk_tmr.h"
#include "wk_usart.h"
#include "wk_usbfs.h"
#include "wk_dma.h"
#include "wk_gpio.h"
#include "wk_system.h"

extern uint32_t tick;

#define UART_SEND(n, l) uart1_send_data(n, l)
#define UART_LOOP()			uart1_loop()

gpio_type *ports[] ={
  GPIOA,
	GPIOB,
	GPIOC,
	GPIOD,
	GPIOE
};

static void uart_send_read_gpio_level(uint8_t gpio_num) {
	uint8_t command[10], i;
	uint32_t tmp_tick;
	i = 0;
	command[i++] = 0x55;
	command[i++] = 0xaa;
	command[i++] = 0;
	command[i++] = gpio_num;
	command[i++] = gpio_num;
	UART_SEND(command, i);
	tmp_tick = tick;
	while((tmp_tick - tick) < 1000) {
		UART_LOOP();
	}
}

uint8_t wait_for_gpio_read(uint8_t read_gpio_num, uint8_t pass_level) {
	uint8_t read_level;
	
	uart_send_read_gpio_level(read_gpio_num);
	wait_read_gpio_reack();
	return (read_level == !!(pass_level));
}


uint8_t test_input(uint8_t drv_gpio_num, uint8_t drv_level, uint8_t tar_gpio_num, uint8_t pass_level) {
    uint8_t port_index, pin_index;
    port_index = drv_gpio_num / 16;
    pin_index = drv_gpio_num % 16;

		gpio_output_data_bit_read(ports[porrt_index], drv_level);
		// Send command to get the read level

		return (level == (!!pass_level));
}

