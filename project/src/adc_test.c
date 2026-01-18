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

#define TOTAL_CHANNEL	10
#define MAX_ADC_CHANNEL	6
#define ADC1_CHANNELS	6
#define ADC3_CHANNELS 4

#define ADC3_START_INDEX	ADC1_CHANNELS

static uint16_t temp_buffer[MAX_ADC_CHANNEL];
static float gain[TOTAL_CHANNEL] ={10, 10, 10, 10, 10, 10, 5, 5, 5, 5};

/**
  * @brief start_adc.
  * @param  adc: ADC1\ADC3
  * @retval none
  */
static void sample(adc_type *adc, dma_type *dma, dma_channel_type* dma_channel, uint16_t buffer_count) {
	adc_ordinary_software_trigger_enable(adc, TRUE);
	if(dma_channel == DMA1_CHANNEL1) {
		while(dma->sts_bit.fdtf1 == 0);
		dma->clr_bit.fdtfc1 = 1;
	}
	else if(dma_channel == DMA1_CHANNEL2) {
		while(dma->sts_bit.fdtf2 == 0);
		dma->clr_bit.fdtfc2 = 1;
	}
}

/**
  * @brief start_adc
  * @param  adc: ADC1\ADC3
  * @retval none
  */
static void prepare_adc(adc_type *adc, dma_type *dma, dma_channel_type* dma_channel, uint16_t buffer_count) {
	dma_channel->ctrl_bit.chen = 0;
	dma_channel->dtcnt = buffer_count;
	dma_channel->paddr = adc->odt;
	dma_channel->maddr = (uint32_t)temp_buffer;
	dma_channel->ctrl_bit.chen = 1;
	sample(adc, dma, dma_channel, buffer_count);
}

/**
  * @brief start_adc.
  * @param  adc: ADC1\ADC3
  * @retval none
  */
static void start_adc(adc_type *adc, uint16_t *result) {
	uint8_t i, buffer_count;
	if (adc == ADC1) {
		buffer_count = ADC1_CHANNELS;
		prepare_adc(adc, DMA1, DMA1_CHANNEL1, buffer_count);
	}
	else if (adc == ADC3) {
		buffer_count = ADC3_CHANNELS;
		prepare_adc(adc, DMA1, DMA1_CHANNEL2, buffer_count);
	}
	for(i=0;i<buffer_count;i++) {
		result[i] = temp_buffer[i];
	}
}

uint8_t test_adc(uint8_t channel, float low, float high) {
	uint16_t adc_values[TOTAL_CHANNEL];
	float result;
	
	if(channel > ADC1_CHANNELS) start_adc(ADC1, adc_values);
	else start_adc(ADC3, &adc_values[ADC3_START_INDEX]);
	result = adc_values[channel] * gain[channel];

	return ((result>low) && (result<high));
}
