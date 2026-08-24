/* EXCERPT - see README for original path and build context */
 if (opcode == 0x1) { // (JSON)
 char *msg = (char *)payload;
 msg[payload_length] = '\0';
 IPCAM_DEBUG("Received JSON message: %s\n", msg);
 
 // json
 cJSON *json = cJSON_Parse(msg);
 if (!json) {
 IPCAM_DEBUG("Invalid JSON format\n");
 
 cJSON *error_json = cJSON_CreateObject();
 cJSON_AddStringToObject(error_json, "status", "error");
 cJSON_AddStringToObject(error_json, "message", "Invalid JSON format");
 send_json_response(client_socket, error_json);
 cJSON_Delete(error_json);
 } else {
 cJSON *status = cJSON_GetObjectItem(json, "status");
 if (!status || !cJSON_IsString(status)) {
 IPCAM_DEBUG("Missing or invalid 'status' field\n");
 
 cJSON *error_json = cJSON_CreateObject();
 cJSON_AddStringToObject(error_json, "status", "error");
 cJSON_AddStringToObject(error_json, "message", "Missing 'status' field");
 send_json_response(client_socket, error_json);
 cJSON_Delete(error_json);
 
 cJSON_Delete(json); 
 } else if (strcmp(status->valuestring, "start") == 0) {
 cJSON *file_size = cJSON_GetObjectItem(json, "file_size");
 cJSON *filename = cJSON_GetObjectItem(json, "filename");
 
 if (file_size && cJSON_IsNumber(file_size) && filename && cJSON_IsString(filename)) {
 g_upgrade.fileSize = (unsigned int)file_size->valuedouble;
 IPCAM_DEBUG("Transfer starting: %u bytes, file: %s\n", 
 g_upgrade.fileSize, filename->valuestring);
 
 // OK
 cJSON *ready_json = cJSON_CreateObject();
 cJSON_AddStringToObject(ready_json, "status", "ok");
 cJSON_AddStringToObject(ready_json, "type", "start");
 send_json_response(client_socket, ready_json);
 cJSON_Delete(ready_json);

 g_upgrade.status = 1; // 

 } else {
 IPCAM_DEBUG("Invalid start message format\n");
 
 cJSON *error_json = cJSON_CreateObject();
 cJSON_AddStringToObject(error_json, "status", "error");
 cJSON_AddStringToObject(error_json, "type", "start");
 cJSON_AddStringToObject(error_json, "message", "Invalid start message format");
 send_json_response(client_socket, error_json);
 cJSON_Delete(error_json);
 }
 
 } else if (strcmp(status->valuestring, "complete") == 0) {
 IPCAM_DEBUG("Client reported transfer complete\n");
 
 // ok
 cJSON *success_json = cJSON_CreateObject();
 cJSON_AddStringToObject(success_json, "status", "ok");
 cJSON_AddStringToObject(success_json, "type", "complete");
 cJSON_AddNumberToObject(success_json, "total_received", total_received);
 send_json_response(client_socket, success_json);
 cJSON_Delete(success_json);

 g_upgrade.status = 2;

