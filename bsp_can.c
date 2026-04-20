/*
 * _______________#########_______________________ 
 * ______________############_____________________ 
 * ______________#############____________________ 
 * _____________##__###########___________________ 
 * ____________###__######_#####__________________ 
 * ____________###_#######___####_________________ 
 * ___________###__##########_####________________ 
 * __________####__###########_####_______________ 
 * ________#####___###########__#####_____________ 
 * _______######___###_########___#####___________ 
 * _______#####___###___########___######_________ 
 * ______######___###__###########___######_______ 
 * _____######___####_##############__######______ 
 * ____#######__#####################_#######_____ 
 * ____#######__##############################____ 
 * ___#######__######_#################_#######___ 
 * ___#######__######_######_#########___######___ 
 * ___#######____##__######___######_____######___ 
 * ___#######________######____#####_____#####____ 
 * ____######________#####_____#####_____####_____ 
 * _____#####________####______#####_____###______ 
 * ______#####______;###________###______#________ 
 * ________##_______####________####______________ 
 */
/*
 *   佛曰:  
 *        写字楼里写字间，写字间里程序员；  
 *        程序人员写程序，又拿程序换酒钱。  
 *        酒醒只在网上坐，酒醉还来网下眠；  
 *        酒醉酒醒日复日，网上网下年复年。  
 *        但愿老死电脑间，不愿鞠躬老板前；  
 *        奔驰宝马贵者趣，公交自行程序员。  
 *        别人笑我忒疯癫，我笑自己命太贱；  
 *        不见满街漂亮妹，哪个归得程序员？
 */

#include "bsp_can.h"
#include "can.h"
#include "power_loop.h"
#include "Super_Cap.h"
extern CAN_HandleTypeDef hcan;

Rx_data_t Rx_data;
Tx_data_t Tx_data;
CAN_FilterTypeDef can_filter_st;
int q = 1,w =2,e=3,r;
uint32_t can_tick = 0;

void can_flit_init(void)
{
    CAN_FilterTypeDef can_filter_st;
    can_filter_st.FilterActivation = ENABLE;
    can_filter_st.FilterMode = CAN_FILTERMODE_IDMASK;
    can_filter_st.FilterScale = CAN_FILTERSCALE_32BIT;
    can_filter_st.FilterIdHigh = 0x0000;
    can_filter_st.FilterIdLow = 0x0000;
    can_filter_st.FilterMaskIdHigh = 0x0000;
    can_filter_st.FilterMaskIdLow = 0x0000;
    can_filter_st.FilterBank = 0;
    can_filter_st.FilterFIFOAssignment = CAN_RX_FIFO0;
    q=HAL_CAN_ConfigFilter(&hcan, &can_filter_st);

    //启动CAN通信
    w=HAL_CAN_Start(&hcan);

    //开启CAN接收中断
    e=HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING);
    HAL_NVIC_EnableIRQ(CAN_RX0_IRQn);
}
uint16_t sssss;
//void can_send(void)
//{
//  	CAN_TxHeaderTypeDef tx_header;
//	  uint8_t sendbuf[8];
//	
//	  uint32_t	pTxMailbox;
//    // uint16_t send = 101*100;
//    uint32_t cap_v_send,power_set,mode,real_power;

//    cap_v_send = (uint16_t)(power.cap_v *1000);
//    power_set = (uint16_t)(control.power_set *100);
//    mode = m_code;
//    real_power = (uint16_t)(power.cha_p*100);
//    sendbuf[0] = cap_v_send >> 8;
//    sendbuf[1] = cap_v_send;   
//    sendbuf[2] = power_set >> 8;
//    sendbuf[3] = power_set;
//    sendbuf[4] = real_power >> 8;
//    sendbuf[5] = real_power;
//    sendbuf[6] = mode >> 8;
//    sendbuf[7] = mode;

//	  tx_header.StdId = 0x211;
//    tx_header.IDE   = CAN_ID_STD;
//    tx_header.RTR   = CAN_RTR_DATA;
//    tx_header.DLC   = 0x08;
//  	HAL_CAN_AddTxMessage(&hcan, &tx_header, sendbuf,&pTxMailbox);

//}

int16_t cap_C_;
int16_t dcdc_c_;
void can_send(Tx_data_t *data)
{
  	CAN_TxHeaderTypeDef tx_header;
	  uint8_t sendbuf[8];
	
	  uint32_t	pTxMailbox;
    
    
    data->cap_v=(int16_t)(power.cap_v*10);
//    if(data->cap_percent)
    data->If_wireless_wrong=if_wire_cant;
    data->wireless_state=0;
    data->cap_wrong_code=(uint8_t)m_code;
    if(mode.from==FROM_SC)
    {
      data->real_power=(int16_t)(power.cha_p*10);//仅在超电模式下数据正常
    }
    else data->real_power=0;
    
    if(mode.from==FROM_WL)
    {
     data->cap_state=wireless_in;
    }
    else 
    {
     if(mode.sp_strategy==SP_JUST_OUT)
      data->cap_state=just_out;
     else data->cap_state=normol_cap;
    }
    cap_C_=(int16_t)(power.cap_c*100);
    dcdc_c_=(int16_t)(power.dcdc_c*100);
//    
//    sendbuf[0]=data->cap_v>>8;
//    sendbuf[1]=data->cap_v;
//    sendbuf[2]=cap_C_>>8;
//    sendbuf[3]=cap_C_;
//    sendbuf[4]=dcdc_c_>>8;
//    sendbuf[5]=dcdc_c_;
//    sendbuf[6]=data->real_power>>8;
//    sendbuf[7]=data->real_power;
    
    
    
    sendbuf[0]=data->cap_v>>8;
    sendbuf[1]=data->cap_v;
    sendbuf[2]=data->If_wireless_wrong;
    sendbuf[3]=data->wireless_state;
    sendbuf[4]=data->cap_wrong_code;
    sendbuf[5]=data->cap_state;
    sendbuf[6]=data->real_power>>8;
    sendbuf[7]=data->real_power;

    
	  tx_header.StdId = 0x211;
    tx_header.IDE   = CAN_ID_STD;
    tx_header.RTR   = CAN_RTR_DATA;
    tx_header.DLC   = 0x08;
  	HAL_CAN_AddTxMessage(&hcan, &tx_header, sendbuf,&pTxMailbox);
}

uint16_t limit,pow_d,two,ssa;
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *can_handle)
{  
  ssa++;
	uint8_t rx_data[8];
	CAN_RxHeaderTypeDef rx_header;

		if(HAL_CAN_GetRxMessage(&hcan,CAN_RX_FIFO0,&rx_header,rx_data) == HAL_OK)
		{
			switch(rx_header.StdId)
			{
				case 0x210:
				{  
          
          Rx_data.If_ready_to_wireless=rx_data[0];
          Rx_data.If_clear_wire_wrong=rx_data[1];
          Rx_data.powe_set = (rx_data[2]<<8 | rx_data[3]);

          
          
          control.rx_power_set = Rx_data.powe_set/100;
          can_tick = HAL_GetTick();
        }
      }
    }

}








