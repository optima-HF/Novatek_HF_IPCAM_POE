/* EXCERPT - see README for original path and build context */
		case LWS_CALLBACK_RECEIVE:
			amsg.first = (char)lws_is_first_fragment(wsi);
			amsg.final = (char)lws_is_final_fragment(wsi);
			amsg.binary = (char)lws_frame_is_binary(wsi);
			n = (int)lws_ring_get_count_free_elements(pss->ring);
			if (!n) {
				lwsl_user("dropping!\n");
				break;
			}

			if (amsg.final)
				pss->msglen = 0;
			else
				pss->msglen += (uint32_t)len;

			amsg.len = len;
			if(amsg.binary != 1) //
			{
				//printf("\033[1;31m func:%s line:%d \n\033[0m",__func__,__LINE__);
				char buffTmp[len+1] = {0};
				memcpy_s(buffTmp,sizeof(buffTmp), in,len);
				int fd = lws_get_socket_fd(wsi);
				if(amsg.final == 1) //
				{
					if(amsg.first == 1) //,data
					{
						dataMap[fd] = "";
					}
					dataMap[fd] += buffTmp;
#if 0					
#ifndef USE_TASK_QUEUE	
					CWebSocketServerManage::getInstance()->OnMessageProcess(wsi, dataMap[fd]); //
#else
					string sJson = dataMap[fd];
			
					Json::Reader reader;
				 Json::Value root;
					Json::Value objData;
					
					 if(reader.parse(sJson, root) == false)
				 {
						CWebSocketServerManage::getInstance()->WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_NONE, WEB_RET_CMD_JSON_ERROR, "Json Error", objData);
				 	break;
				 }
					 
					int cmd = WEBSOCKET_CMD_NONE;

					if(root["cmd"].isInt())
					{
						cmd = root["cmd"].asInt();
					}else{
						CWebSocketServerManage::getInstance()->WebSocket_Api_RetMessage(wsi, WEBSOCKET_CMD_NONE, WEB_RET_CMD_JSON_ERROR, "Json Cmd Error", objData);
						break;
					}

					if(cmd == WEBSOCKET_CMD_REQ_CLOSE_SOCKET || cmd == WEBSOCKET_CMD_REQUEST_VIDEO_PLAY)
					{
						CWebSocketServerManage::getInstance()->OnMessageProcess(wsi, dataMap[fd]);
					}else{
						StTaskData stTaskData;
						stTaskData.wsi = wsi;
						stTaskData.data = dataMap[fd];
						m_taskMutex.Enter();
						m_requestTaskQueue.push_back(stTaskData);
						m_taskMutex.Leave();
					}
#endif
#else
				g_CWebSocketServerManage.OnMessageProcess(wsi, dataMap[fd]); //
#endif
