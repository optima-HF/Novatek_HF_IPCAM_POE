/************************************************************\
* Copyright (c)2025-2028, Hi-focus Electronics India Private Limited.
* All Rights Reserved.
* 
* FileName: AppConfig.h
* Author: 
* Version: 1.0
* Date: 2025-10-25
* Description: 
* 
\************************************************************/

#ifndef __AppConfig_H__
#define __AppConfig_H__

#include <string>
#include <unordered_map>
#include <vector>
#include "System/Object.h"

struct lua_State;
typedef struct lua_State lua_State;

/*!
	\class AppConfig
	\brief  
 */
class AppConfig {
public:
	/*!
	  \fn     AppConfig * instance()
	  \brief   AppConfig
	*/
	PATTERN_SINGLETON_DECLARE(AppConfig);

	/*!
	  \fn     std::string getString(std::string key, std::string defaultValue="")
	  \brief   
	          LUA,
	          LUA
	  \param  key            Global.HideLogo
	  \param  defaultValue   
	  \return 
	*/
	std::string getString(std::string key, std::string defaultValue="");
	
	/*!
	  \fn     double   getNumber(std::string key, double defaultValue = 0)
	  \brief   double,getString
	  \param  key            Global.HideLogo
	  \param  defaultValue   
	  \return 
	*/
	double   getNumber(std::string key, double defaultValue = 0);

	/*!
	  \fn     int	loadFromFile(std::string filename)
	  \brief   LUA
	  \param  filename    
	  \return 0
	*/
	int	   loadFromFile(std::string filename);
private:
	AppConfig();
	~AppConfig();
	
		


    std::unordered_map<std::string, double> configMap_num;
    std::unordered_map<std::string, std::string> configMap_string;

};

#endif

