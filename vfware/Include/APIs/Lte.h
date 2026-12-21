/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: Lte.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __PAL_LTE_H__
#define __PAL_LTE_H__

#ifdef __cplusplus
extern "C" {
#endif

#define AT_OK 0
#define AT_ERROR -1

#define AT_RX_BUF_LEN 256 /*ATbuffer*/
#define AT_TX_BUF_LEN 128 /*ATbuffer*/


/*AT+CMEE AT*/
#define SIM_NOT_INSERTED		-10	//SIM
#define SIM_PIN_REQUIRED		-11	//SIMPIN
#define SIM_PUK_REQUIRED		-12	//SIMPUK
#define SIM_FAILURE				-13	//SIM
#define SIM_BUSY				-14	//SIM
#define SIM_WRONG 				-15	//SIM
#define INCORRECT_PASSWD		-16	//
#define SIM_PIN2_REQUIRED		-17	//SIMPIN2
#define SIM_PUK2_REQUIRED		-18	//SIMPUK2
#define MEMORY_FULL				-20	//

#define SIMSWITCH	"AT+SIMSWITCH"
#define CFUN    	"AT+CFUN"
#define CGDCONT  	"AT+CGDCONT"

#define ICCID    	"AT+CCID"
#define CIMI     	"AT+CIMI"
#define CGSN     	"AT+CGSN"
#define CGREG    	"AT+CGREG?"
#define CGACT    	"AT+CGACT?"
#define CSQ      	"AT+CSQ"
#define COPS      	"AT+COPS"
#define SYSNV      	"AT+SYSNV"
#define CREG      	"AT+CREG"
#define CPIN      	"AT+CPIN?"
#define CNUM        "AT+CNUM?"//

/*SIMCOM AT*/
#define QUERY_DIALMODE  "AT+DIALMODE?" //
#define SET_DIALMODE  "AT+DIALMODE" //
#define USBNETIP   "AT+USBNETIP" //RNDIS/ECMip
#define ATE   "ATE0" 

/*quectel*/
#define QCRMCALL  "AT$QCRMCALL"
#define QNETDEVSTATUS "AT+QNETDEVSTATUS?"
#define QCFG  "AT+QCFG"
#define CGATT  "AT+CGATT"
#define QNETDEVCTL  "AT+QNETDEVCTL"
#define CESQ  "AT+CESQ"
#define EGMR  "AT+EGMR"


/*Huasim*/
#define ATI  "ATI"
#define CEREG      	"AT+CEREG?"

/// Lte
/// 
/// \param	
/// \retval <0 
/// \retval 0 
int LteCreate(void);


/// Lte
/// 
/// \param 
/// \retval <0 
/// \retval 0 
int LteDestory(void);

	
/// Lte
/// 
/// \param 
/// \retval 0  
/// \retval <0  
//int LteOpen(MANUFACTURER *mfg);


/// Lte
/// 
/// \param 
/// \retval 0  
/// \retval <0  
int LteClose(void);

/// Lte
/// 
/// \param [in] pData 
/// \param [in] len 
/// \retval >0  
/// \retval <=0 
int LteWrite(void* pData, unsigned int len);


/// Lte
/// 
/// \param [in] pData 
/// \param [in] len 
/// \return >0  
/// \retval <=0 
int LteRead(void* pData, unsigned int len, int iTimeout);

/**@brief		 SIM
 * @param[in]	 
 * @param[out]	 
 * @return		 0-,1-
*/
int GetLteNetworkStatus(void);

/**@brief        SIM
 * @param[in]    SIMNo , 1-SIM1, 2-SIM2
 * @param[out]   
 * @return       0- -
*/
int Set_AT_SIMSWITCH(int SIMNo);
/**@brief        
 * @param[in]    mode, 0-, 1-
 * @param[out]   
 * @return       0- -
*/
int Set_AT_CFUN(int mode);
/**@brief        APN
 * @param[in]    apn,GGSN
 * @param[in]    pdpAddr,IP
 * @param[out]   
 * @return       0- -
*/
int Set_AT_CGDCONT(int index, char* apn, char *pdpAddr, char *pdpType);


/**@brief        4G
 * @param[in]    mode
 * @param[out]   
 * @return       0- -
*/
int Set_AT_SYSNV(int mode);

/**@brief        SIMICCID
 * @param[in]    
 * @param[out]   response, ICCID()
 * @return       0- -
*/
int Query_AT_ICCID(char* response);
/**@brief        SIMIMSI
 * @param[in]    
 * @param[out]   response, IMSI()
 * @return       0- -
*/
int Query_AT_CIMI(char* response);
/**@brief        SIMIMEI
 * @param[in]    
 * @param[out]   response, IMEI()
 * @return       0- -
*/
int Query_AT_CGSN(char* response);
/**@brief        SIM
 * @param[in]    
 * @param[out]   
 * @return       0-ME 
 				 1-
 				 2- ME (PLMN)
 				 -
*/
int Query_AT_CGREG(void);
/**@brief        SIM
 * @param[in]    
 * @param[out]   
 * @return       0-, 1-, -
*/
int Query_AT_CGACT(void);
/**@brief        SIM,0~99
 * @param[in]    
 * @param[out]   
 * @return       >= 0 -
*/
int Query_AT_CSQ(void);
/**@brief        
 * @param[in]    
 * @param[out]   
 * @return       1-SIM1(), 2-SIM2() -
*/
int Query_AT_SIMSWITCH(void);

/**@brief		 
 * @param[in]	 
 * @param[out]	 
 * @return		 1-,2-,3-,-
*/
int Query_AT_COPS(void);
/**@brief        4G
 * @param[in]    
 * @param[out]   
 * @return       >=  -
*/
int Query_AT_SYSNV(void);

/**@brief        (location area code LAC, id cell)
 * @param[in]    
 * @param[out]   resLac, 
 				 resCell,  
 * @return       >=  -
*/
int Query_AT_CREG(char* resLac, char* resCell);

/**@brief        SIMPIN
 * @param[in]    
 * @param[out]   
 * @return       0-READY: ME
 				 1-SIM PIN: MESIMPIN
 				 2-SIM PUK: MESIMPUK
 				 3-SIM PIN2: MESIMPIN2
 				 4-SIM PUK2: MESIMPUK2
 				 5-SIM REMOVED: SIM
 				 -
*/
int Query_AT_CPIN(void);

int Set_AT_CGATT(int mode);
int Query_AT_CGATT(void);

/**@brief        SIM
 * @param[in]    
 * @param[out]   rxlex 
 				 ber ()
 				 rscp 
 				 ecno Ec/No
 				 rsrq 
 				 rsrp 
 * @return       >= 0 
*/
int Query_AT_CESQ(int *rxlex, int *ber, int *rscp, int *ecno, int *rsrq, int *rsrp);


/**@brief		 pingIP
 * @param[in]	 
 * @param[out]	 
 * @return		 0-100,,0-,100-
*/
int PingIPAddr(char *ipAddr, char *eth, int sendCnt);

/**@brief		
* @param[out]	
* @return		
*/
int Query_AT_SignalLevel();

void OSD_SetModulStstus(int value);

#ifdef __cplusplus
}
#endif

#endif //__PAL_LTE_H__


