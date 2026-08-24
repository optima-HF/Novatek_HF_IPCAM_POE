/* EXCERPT - see README for original path and build context */
int CWebServerManager::httpsManagerConfigure(int enable, int port)
{
 if (enable) {
 // Enable HTTPS
 if (httpsEnabled && httpsEndpoint && httpsEndpoint->port == port) {
 printf("HTTPS already enabled on port %d \n", port);
 return 0; // Already enabled on same port
 }

 /* Use address-change API to avoid breaking active connections on destroy+create */
 if (httpsEnabled && httpsEndpoint && httpsEndpoint->port != port) {
 if (httpSetEndpointAddress(httpsEndpoint, "0.0.0.0", port) == 0) {
 printf("HTTPs listen port changed to %d (httpSetEndpointAddress)\n", port);
 httpsEnabled = 1;
 return 0;
 }
 printf("httpSetEndpointAddress failed for HTTPs, recreating endpoint\n");
 }

 HttpHost *host;
 HttpRoute *route;
 host = httpGetDefaultHost();
 if (host && host->defaultRoute) {
 route = host->defaultRoute;
 if (route->ssl && !sslConfig) { // Clone only when sslConfig is empty
 // Clone the existing SSL configuration instead of creating new one
 sslConfig = mprCloneSsl(route->ssl);
 if (!sslConfig) {
 printf("Failed to clone SSL configuration\n");
 return -1;
 }
 printf("Reusing SSL configuration from config file\n");
 printf("Certificate: %s\n", route->ssl->certFile ? route->ssl->certFile : "none");
 printf("Key: %s\n", route->ssl->keyFile ? route->ssl->keyFile : "none");
 } else if (route->ssl && sslConfig) {
 printf("SSL configuration already exists, reusing existing one\n");
 } else {
 printf("No SSL configuration found in default host\n");
 }
 }
 if (createHttpsEndpoint(port) < 0) {
 httpsEnabled = 0;
 return -1;
 }
 
 httpsEnabled = 1;
 printf("HTTPS enabled on port %d \n", port);
 
 } else {
 // Disable HTTPS
 if (httpsEnabled && httpsEndpoint) {
 destroyHttpsEndpoint();
 httpsEnabled = 0;
 printf("HTTPS disabled Success\n");
 }
 }
 
 return 0;
}
