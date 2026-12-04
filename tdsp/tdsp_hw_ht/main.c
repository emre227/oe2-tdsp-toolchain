#include <stdint.h>
#include <xtensa/tie/hifi3z_lark.h>
#include <xtensa/xtruntime.h>
#include "tdsp_model_wrapper.h"
#include "tdsp_data_container.h"
#include <xtensa/hal.h> //tmp
#include <xtensa/config/core.h>
static uint8_t cp1_save[XCHAL_CP1_SA_SIZE] __attribute__((aligned(XCHAL_CP1_SA_ALIGN)));

#define DS_IRQ_ID 4
#define DS_INPUT_EQ 12
#define DBG_WIN 40000

#define TC_MAX 480 // fs/fs_ht = 48000hz/100hz
volatile uint16_t task_counter = 0;

static volatile uint32_t imu_pending = 0;
volatile tdsp_data_container tdsp_data_container_instance;

void ds_handler(void *arg);

typedef struct { uint32_t step_avg, step_max, isr_max, overrun_count, idx; } tdsp_dbg_t; //tmp
volatile tdsp_dbg_t tdsp_dbg; //tmp
static uint32_t dbg_sum, dbg_cnt, dbg_max, dbg_isr_max; //tmp



int main(void)
{
		tdsp_model_wrapper_initialize();
		_xtos_set_interrupt_handler_arg(DS_IRQ_ID, ds_handler, NULL);
		_xtos_interrupt_enable(DS_IRQ_ID);

		// isr setup done
		tdsp_data_container_instance.isr_ready = 1;

	  	for (;;) {
	  	  if (imu_pending) {

	  	    tdsp_model_wrapper_step1();

	  	  imu_pending = 0;
	  	  }
	  	}
		return 0;
	}


void ds_handler(void *arg)
{

	// give out last sample
	LKUPMEMST(0x80, ((uint32_t)tdsp_model_wrapper_Y.audio_out) << 8 );
	// read audio sample
	tdsp_model_wrapper_U.audio_in = (int16_t)(LKUPMEMLD(DS_INPUT_EQ) >> 8);

	if(task_counter == 0){
		// check if imu_pending is still true = calc didnt finish before next ISR
		if(imu_pending){
			tdsp_dbg.overrun_count++;
		}

		imu_pending = 1;
	}

	task_counter++;
	if(task_counter == TC_MAX){
		task_counter = 0;
	}

	uint32_t t_isr = xthal_get_ccount(); //tmp
	tdsp_data_container_instance.isr_count++;
	uint32_t ts = tdsp_data_container_instance.time_stamp;

	if(ts != tdsp_data_container_instance.last_time_stamp){
		//overwrite if new data
		tdsp_model_wrapper_U.data_container = tdsp_data_container_instance;
		tdsp_data_container_instance.last_time_stamp = ts;
	}

	/// step filter
	uint32_t t0 = xthal_get_ccount(); //tmp
	xthal_save_cp1(cp1_save);        // save hifi registers of imu calc
	tdsp_model_wrapper_step0();
	xthal_restore_cp1(cp1_save);     // write back
	tdsp_dbg.idx = tdsp_model_wrapper_B.RateTransition4;   //tmp
	uint32_t dt = xthal_get_ccount() - t0; //tmp
	dbg_sum += dt; dbg_cnt++; if (dt > dbg_max) dbg_max = dt; //tmp

	uint32_t dt_isr = xthal_get_ccount() - t_isr; //tmp
	if (dt_isr > dbg_isr_max) dbg_isr_max = dt_isr; //tmp
	if (dbg_cnt >= DBG_WIN) {
	    tdsp_dbg.step_avg = dbg_sum / dbg_cnt;
	    tdsp_dbg.step_max = dbg_max;
	    tdsp_dbg.isr_max  = dbg_isr_max;
	    dbg_sum = dbg_cnt = dbg_max = dbg_isr_max = 0;
	}

}
