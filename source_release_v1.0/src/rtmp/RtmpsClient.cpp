
#include "RtmpsClient.h"
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <ifaddrs.h>
#include <errno.h>
#include "Main.h"
#include "rtmpdump_api.h"
#include "Functions/AudioManager.h"
#include "openssl/provider.h"
#include <stdint.h>

static unsigned int rtmp_dts_ms_from_pts(int64_t pts_ms)
{
	if (pts_ms < 0) {
		return 0;
	}
	if (pts_ms > (int64_t)0xFFFFFFFFu) {
		return 0xFFFFFFFFu;
	}
	return (unsigned int)pts_ms;
}

#ifdef LIBACC
// G.711 A?
static const int16_t alaw_table[256] = {
	-5504, -5248, -6016, -5760, -4480, -4224, -4992, -4736,
	-7552, -7296, -8064, -7808, -6528, -6272, -7040, -6784,
	-2752, -2624, -3008, -2880, -2240, -2112, -2496, -2368,
	-3776, -3648, -4032, -3904, -3264, -3136, -3520, -3392,
	-22016, -20992, -24064, -23040, -17920, -16896, -19968, -18944,
	-30208, -29184, -32256, -31232, -26112, -25088, -28160, -27136,
	-11008, -10496, -12032, -11520, -8960, -8448, -9984, -9472,
	-15104, -14592, -16128, -15616, -13056, -12544, -14080, -13568,
	-344, -328, -376, -360, -280, -264, -312, -296,
	-472, -456, -504, -488, -408, -392, -440, -424,
	-88, -72, -120, -104, -24, -8, -56, -40,
	-216, -200, -248, -232, -152, -136, -184, -168,
	-1376, -1312, -1504, -1440, -1120, -1056, -1248, -1184,
	-1888, -1824, -2016, -1952, -1632, -1568, -1760, -1696,
	-688, -656, -752, -720, -560, -528, -624, -592,
	-944, -912, -1008, -976, -816, -784, -880, -848,
	5504, 5248, 6016, 5760, 4480, 4224, 4992, 4736,
	7552, 7296, 8064, 7808, 6528, 6272, 7040, 6784,
	2752, 2624, 3008, 2880, 2240, 2112, 2496, 2368,
	3776, 3648, 4032, 3904, 3264, 3136, 3520, 3392,
	22016, 20992, 24064, 23040, 17920, 16896, 19968, 18944,
	30208, 29184, 32256, 31232, 26112, 25088, 28160, 27136,
	11008, 10496, 12032, 11520, 8960, 8448, 9984, 9472,
	15104, 14592, 16128, 15616, 13056, 12544, 14080, 13568,
	344, 328, 376, 360, 280, 264, 312, 296,
	472, 456, 504, 488, 408, 392, 440, 424,
	88, 72, 120, 104, 24, 8, 56, 40,
	216, 200, 248, 232, 152, 136, 184, 168,
	1376, 1312, 1504, 1440, 1120, 1056, 1248, 1184,
	1888, 1824, 2016, 1952, 1632, 1568, 1760, 1696,
	688, 656, 752, 720, 560, 528, 624, 592,
	944, 912, 1008, 976, 816, 784, 880, 848
};

// G.711 ?
static const int16_t ulaw_table[256] = {
	-32124, -31100, -30076, -29052, -28028, -27004, -25980, -24956,
	-23932, -22908, -21884, -20860, -19836, -18812, -17788, -16764,
	-15996, -15484, -14972, -14460, -13948, -13436, -12924, -12412,
	-11900, -11388, -10876, -10364, -9852, -9340, -8828, -8316,
	-7932, -7676, -7420, -7164, -6908, -6652, -6396, -6140,
	-5884, -5628, -5372, -5116, -4860, -4604, -4348, -4092,
	-3900, -3772, -3644, -3516, -3388, -3260, -3132, -3004,
	-2876, -2748, -2620, -2492, -2364, -2236, -2108, -1980,
	-1884, -1820, -1756, -1692, -1628, -1564, -1500, -1436,
	-1372, -1308, -1244, -1180, -1116, -1052, -988, -924,
	-876, -844, -812, -780, -748, -716, -684, -652,
	-620, -588, -556, -524, -492, -460, -428, -396,
	-372, -356, -340, -324, -308, -292, -276, -260,
	-244, -228, -212, -196, -180, -164, -148, -132,
	-120, -112, -104, -96, -88, -80, -72, -64,
	-56, -48, -40, -32, -24, -16, -8, 0,
	32124, 31100, 30076, 29052, 28028, 27004, 25980, 24956,
	23932, 22908, 21884, 20860, 19836, 18812, 17788, 16764,
	15996, 15484, 14972, 14460, 13948, 13436, 12924, 12412,
	11900, 11388, 10876, 10364, 9852, 9340, 8828, 8316,
	7932, 7676, 7420, 7164, 6908, 6652, 6396, 6140,
	5884, 5628, 5372, 5116, 4860, 4604, 4348, 4092,
	3900, 3772, 3644, 3516, 3388, 3260, 3132, 3004,
	2876, 2748, 2620, 2492, 2364, 2236, 2108, 1980,
	1884, 1820, 1756, 1692, 1628, 1564, 1500, 1436,
	1372, 1308, 1244, 1180, 1116, 1052, 988, 924,
	876, 844, 812, 780, 748, 716, 684, 652,
	620, 588, 556, 524, 492, 460, 428, 396,
	372, 356, 340, 324, 308, 292, 276, 260,
	244, 228, 212, 196, 180, 164, 148, 132,
	120, 112, 104, 96, 88, 80, 72, 64,
	56, 48, 40, 32, 24, 16, 8, 0
};
#endif

//RTMP
typedef struct {
	char protocol[16];
	char host[256];
	unsigned int port;
	char app[256];
	char playpath[512];
} RTMP_URL;

int ParseRtmpUrl(const char* url, RTMP_URL* result)
{
	char* p, * end, * col, * ques, * slash;

	memset(result, 0, sizeof(RTMP_URL));
	result->port = 1935;

	// "://"
	p = strstr(url, "://");
	if (!p) {
		printf("%s:%d Error: The URL format is incorrect. It is missing ://\n", __func__, __LINE__);
		return -1;
	}

	int proto_len = p - url;
	if (proto_len >= sizeof(result->protocol)) {
		printf("%s:%d Error: The name of the agreement is too long\n", __func__, __LINE__);
		return -1;
	}
	strlcpy(result->protocol, url, sizeof(result->protocol));
	result->protocol[proto_len] = '\0';

	// "://"
	p += 3;
	if (*p == 0) {
		printf("%s:%d Error: The hostname is missing in the URL.\n", __func__, __LINE__);
		return -1;
	}

	end = p;
	while (*end && *end != ':' && *end != '/' && *end != '?') {
		end++;
	}

	int host_len = end - p;
	if (host_len >= sizeof(result->host)) {
		printf("%s:%d Corrected sentence: The hostname is too long.\n", __func__, __LINE__);
		return -1;
	}
	strlcpy(result->host, p, sizeof(result->host));
	result->host[host_len] = '\0';

	// ?
	if (*end == ':') {
		col = end;
		end++;
		char* port_end = end;
		while (*port_end && isdigit(*port_end)) {
			port_end++;
		}
		int port_len = port_end - end;
		char port_str[16];
		strlcpy(port_str, end, sizeof(port_str));
		port_str[port_len] = '\0';
		result->port = strtol(port_str,NULL,10);
		end = port_end;
	}

	if (*end == '/') {
		slash = end + 1;
		char* app_end = slash;
		while (*app_end && *app_end != '/' && *app_end != '?') {
			app_end++;
		}

		int app_len = app_end - slash;
		if (app_len > 0 && app_len < sizeof(result->app)) {
			strlcpy(result->app, slash, sizeof(result->app));
			result->app[app_len] = '\0';
		}

		if (*app_end == '/') {
			ques = strchr(app_end, '?');
			int playpath_len = (ques ? (ques - app_end - 1) : strnlen(app_end + 1,256));
			if (playpath_len > 0 && playpath_len < sizeof(result->playpath)) {
				strlcpy(result->playpath, app_end + 1, sizeof(result->playpath));
				result->playpath[playpath_len] = '\0';
			}
		}
	}

	//printf("\033[33m RTMP protocol: %s ,host: %s,port: %d,app: %s,playpath: %s \033[0m\n", 
	//	result->protocol, result->host, result->port, result->app, result->playpath);
	return 0;
}

int CheckNetworkStatus(const char* url)
{
	RTMP_URL parsed = { 0 };
	if (ParseRtmpUrl(url, &parsed) == -1) {
		printf("\033[31m %s:%d parse %s fail \033[0m\n", __func__, __LINE__, url);
		return -1;
	}

	struct ifaddrs* ifaddr, * ifa;
	int active_interfaces = 0;

	if (getifaddrs(&ifaddr) == -1) {
		printf("\033[31m %s:%d getifaddrs fail \033[0m\n", __func__, __LINE__);
		return -1;
	}

	for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next) {
		if (ifa->ifa_addr == NULL || strcmp(ifa->ifa_name, "lo") == 0) continue;

		int family = ifa->ifa_addr->sa_family;
		char interface_name[IFNAMSIZ];
		strlcpy(interface_name, ifa->ifa_name, IFNAMSIZ);

		struct ifreq ifr;
		int sock = socket(AF_INET, SOCK_DGRAM, 0);
		if (sock < 0) continue;

		strlcpy(ifr.ifr_name, interface_name, IFNAMSIZ);
		if (ioctl(sock, SIOCGIFFLAGS, &ifr) == 0) {
			int is_up = (ifr.ifr_flags & IFF_UP) != 0;
			int is_running = (ifr.ifr_flags & IFF_RUNNING) != 0;

			if (is_up && (family == AF_INET || family == AF_INET6)) {
				if (family == AF_INET) {
					struct sockaddr_in* sa = (struct sockaddr_in*)ifa->ifa_addr;
					char ip[INET_ADDRSTRLEN];
					inet_ntop(AF_INET, &(sa->sin_addr), ip, INET_ADDRSTRLEN);
					//printf("\033[33m %s:%d %s IPv4: %s\033[0m\n", __func__,__LINE__,interface_name, ip);
				}

				if (is_up && is_running) {
					active_interfaces++;
				}
			}
		}
		close(sock);
	}

	freeifaddrs(ifaddr);
	if (active_interfaces <= 0) {
		printf("\033[31m %s:%d check Interfaces fail \033[0m\n", __func__, __LINE__);
		return -1;
	}

	//check DNS
	struct addrinfo hints, * res;
	int status;

	memset(&hints, 0, sizeof(hints));
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;

	status = getaddrinfo(parsed.host, NULL, &hints, &res);
	if (status != 0) {
		printf("\033[31m %s:%d getaddrinfo %s fail (%s)\033[0m\n", __func__, __LINE__, parsed.host, gai_strerror(status));
		return -1;
	}

	struct addrinfo* p;
	char ipstr[INET6_ADDRSTRLEN];
	int ip_count = 0;

	for (p = res; p != NULL; p = p->ai_next) {
		void* addr;
		if (p->ai_family == AF_INET) {
			struct sockaddr_in* ipv4 = (struct sockaddr_in*)p->ai_addr;
			addr = &(ipv4->sin_addr);
			inet_ntop(p->ai_family, addr, ipstr, sizeof(ipstr));
			//printf("\033[33m %s:%d %s Parsing to IPv4: %s\033[0m\n", __func__, __LINE__, parsed.host, ipstr);
			ip_count++;
		}
	}

	freeaddrinfo(res);
	if (ip_count <= 0) {
		printf("\033[31m %s:%d check DNS fail \033[0m\n", __func__, __LINE__);
		return -1;
	}

	//check net
	int sockfd;
	struct sockaddr_in server_addr;
	struct timeval timeout;

	sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd < 0) {
		printf("\033[31m %s:%d Socket creation failed \033[0m\n", __func__, __LINE__);
		return -1;
	}

	timeout.tv_sec = 3;
	timeout.tv_usec = 0;
	setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
	setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));

	memset(&server_addr, 0, sizeof(server_addr));
	server_addr.sin_family = AF_INET;
	if (strcmp(parsed.protocol, "rtmp") == 0 || strcmp(parsed.protocol, "RTMP") == 0) {
		if (parsed.port > 0){
			server_addr.sin_port = htons(parsed.port);
		}
		else {
			server_addr.sin_port = htons(1935);
		}
	}else if (strcmp(parsed.protocol, "rtmps") == 0 || strcmp(parsed.protocol, "RTMPS") == 0) {
		if (parsed.port > 0) {
			server_addr.sin_port = htons(parsed.port);
		}
		else {
			server_addr.sin_port = htons(19350);
		}
	}

	if (inet_pton(AF_INET, ipstr, &server_addr.sin_addr) <= 0) {
		printf("\033[31m %s:%d Address conversion failed \033[0m\n", __func__, __LINE__);
		close(sockfd);
		return -1;
	}
	//printf("\033[33m Target server: %s:%d \033[0m\n", EXTERNAL_TEST_HOST, EXTERNAL_TEST_PORT);
	if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
		// printf("\033[31m %s:%d Connection failed - Unable to access the external network \033[0m\n", __func__, __LINE__);
		printf("\033[31m %s:%d Connection failed: %s (errno: %d)\033[0m\n", __func__, __LINE__, strerror(errno), errno);
		close(sockfd);
		return -1;
	}
	close(sockfd);

	return 0;
}


PATTERN_SINGLETON_IMPLEMENT(LibRtmpsClient);

LibRtmpsClient::LibRtmpsClient():CThread("LibRtmpsClient", 20, g_nLogicNum)
{
	m_status = false;
	m_waitIFreamFlag = true;
	m_packet_count = 0;
	m_RtmpIsConnect = 0;
	m_RtmpDelayed = 0;
	memset(m_RtmpUrl,0x00,sizeof(m_RtmpUrl));
	m_cCfgEncode.update();
	m_cCfgEncode.attach(this, ((TCONFIG_PROC)&LibRtmpsClient::onConfigEncode));
	CONFIG_ENCODE& ConfigEncode = m_cCfgEncode.getConfig();
	m_MainFps = ConfigEncode.dstMainFmt[0].vfFormat.nFPS;
	m_MainAudio = ConfigEncode.dstMainFmt[0].bAudioEnable;
	m_SubFps = ConfigEncode.dstExtraFmt[0].vfFormat.nFPS;
	m_SubAudio = ConfigEncode.dstExtraFmt[0].bAudioEnable;
	m_SampleRate = ConfigEncode.dstMainFmt[0].afFormat.nFrequency;
	m_ptkBufVideo.Append(NULL, 10 * 1024);
	m_ptkBufVideo.Reset();
	m_ptkBufVideo.SetIncreaseSize(1024);
	m_ptkBufAudio.Reset(true);
	memset(&m_time_sync, 0, sizeof(m_time_sync));
#ifdef LIBACC
	faacHandle = NULL;
	faacInSamples = 0;
	faacMaxOutBytes = 0;

	m_FaacBuff = NULL;
	m_FaacBuffLen = 0;
	m_PcmInBuff = NULL;
	m_PcmInBuffLen = 0;
	m_Pcm16kBuff = NULL;
	m_Pcm16kBuffLen = 0;
#endif
#ifdef HIFOCUS
	m_RtmpDelayed = 60;
#endif
m_time_manager = rtmp_timestamp_manager_create();
	if (m_time_manager) {
		/* LibRtmpSendAudio(..., 16000, ...) 16kHz */
		rtmp_timestamp_manager_update_config(m_time_manager, (double)m_MainFps, 16000, 512);
	}
}

LibRtmpsClient::~LibRtmpsClient()
{
	m_cCfgEncode.detach(this, ((TCONFIG_PROC)&LibRtmpsClient::onConfigEncode));
	m_ptkBufVideo.Reset();
	m_ptkBufAudio.Reset(true);
#ifdef LIBACC
	if (faacHandle) {
		faacEncClose((faacEncHandle)faacHandle);
		faacHandle = NULL;
	}
	if (m_FaacBuff) {
		free(m_FaacBuff);
		m_FaacBuff = NULL;
		m_FaacBuffLen = 0;
	}
	if (m_PcmInBuff) {
		free(m_PcmInBuff);
		m_PcmInBuff = NULL;
		m_PcmInBuffLen = 0;
	}
	if (m_Pcm16kBuff) {
		free(m_Pcm16kBuff);
		m_Pcm16kBuff = NULL;
		m_Pcm16kBuffLen = 0;
	}
#endif
	if (m_time_manager) {
		rtmp_timestamp_manager_destroy(m_time_manager);
		m_time_manager = NULL;
	}
}

bool LibRtmpsClient::Start(char *url, uint dwStreamType)
{
#ifndef LIBRTMPS
	return false;
#endif
	if(NULL == url){
		return false;
	}
	strlcpy(m_RtmpUrl,url,sizeof(m_RtmpUrl));
	if(!CreateThread())
	{
		printf("CreateThread failed\n");
		return false;
	}
	m_StreamType = dwStreamType;
	StartMedia(dwStreamType);
	trace("######Start Rtmp Client Thread######\n");
	return true;
}

bool LibRtmpsClient::Stop(bool bWaited, uint dwStreamType)
{	
	m_status = false;
	m_bLoop = false;

	DestroyThread(bWaited);

	ClearPacketList();
	StopMedia(dwStreamType);
	memset(&m_time_sync, 0, sizeof(m_time_sync));
	if (m_time_manager) {
		rtmp_timestamp_manager_reset(m_time_manager);
	}

	trace("######Stop Rtmp Client Thread######\n");
	return true;
}

uint64_t LibRtmpsClient::get_boot_time_us() {
	struct timespec ts;

	// MONOTONIC
	if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
		return (uint64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
	}
	return 0;
}

uint64_t LibRtmpsClient::get_boot_time_ms_monotonic() {
	return get_boot_time_us() / 1000;
}

// ?
unsigned int LibRtmpsClient::generate_timestamp(sync_context_t* ctx, int is_audio)
{
	uint64_t current_ms = get_boot_time_ms_monotonic();

	if (ctx->start_time == 0) {
		ctx->start_time = current_ms;
		ctx->base_timestamp = 0;
	}

	unsigned int timestamp = (current_ms - ctx->start_time);

	if (is_audio) {
		ctx->audio_timestamp = timestamp;
	}
	else {
		ctx->video_timestamp = timestamp;
	}

	return timestamp;
}
#ifdef LIBACC
// G.711 A
void LibRtmpsClient::g711a_to_pcm(const uint8_t* g711a_data, int16_t* pcm_data, int samples) {
	for (int i = 0; i < samples; i++) {
		pcm_data[i] = alaw_table[g711a_data[i]];
	}
}

// G.711 
void LibRtmpsClient::g711u_to_pcm(const uint8_t* g711u_data, int16_t* pcm_data, int samples) {
	for (int i = 0; i < samples; i++) {
		pcm_data[i] = ulaw_table[g711u_data[i]];
	}
}

// 8kHz -> 16kHz
void LibRtmpsClient::resample_8k_to_16k(const int16_t* input_8k, int16_t* output_16k, int input_samples) {
	for (int i = 0; i < input_samples - 1; i++) {
		int output_index = i * 2;
		output_16k[output_index] = input_8k[i]; // 
		// ?
		output_16k[output_index + 1] = (input_8k[i] + input_8k[i + 1]) / 2;
	}

	// ?
	if (input_samples > 0) {
		output_16k[(input_samples - 1) * 2] = input_8k[input_samples - 1];
		output_16k[(input_samples - 1) * 2 + 1] = input_8k[input_samples - 1];
	}
}

void LibRtmpsClient::high_quality_resample_8k_to_16k(const int16_t* input_8k, int16_t* output_16k, int input_samples) {
	if (input_samples < 2) {
		for (int i = 0; i < input_samples * 2; i++) {
			output_16k[i] = input_8k[i / 2];
		}
		return;
	}

	for (int i = 0; i < input_samples * 2; i++) {
		float input_pos = i / 2.0f;
		int input_index = (int)input_pos;
		float frac = input_pos - input_index;

		if (input_index < input_samples - 1) {
			output_16k[i] = (int16_t)(input_8k[input_index] * (1.0f - frac) +
				input_8k[input_index + 1] * frac);
		}
		else {
			// ?
			output_16k[i] = input_8k[input_index];
		}
	}
}

int LibRtmpsClient::convert_g711_to_aac(bool is_alaw, unsigned int input_sample_rate, unsigned char* g711_buf, unsigned int g711_len,
	unsigned char* aac16k_buf, const unsigned int aac16k_buf_len, short* pcm_inbuf, const unsigned int pcm_inbuf_len,
	short* pcm16k_buf, const unsigned int pcm16k_buf_len)
{
	// FAAC
	if (!faacHandle)
	{
		faacHandle = faacEncOpen(SAMPLE_RATE, 1, &faacInSamples, &faacMaxOutBytes);
		if (!faacHandle) {
			printf("Error: Failed to open FAAC encoder\n");
			return -1;
		}

		faacEncConfigurationPtr config = faacEncGetCurrentConfiguration(faacHandle);
		config->inputFormat = FAAC_INPUT_16BIT;
		config->mpegVersion = MPEG4;
		config->aacObjectType = LOW;
		config->allowMidside = 1;
		config->useLfe = 0;
		config->useTns = 1;
		config->bitRate = 64000; // 64 kbps
		config->bandWidth = 8000; // 8 kHz bandwidth
		config->quantqual = 100;
		config->outputFormat = 1; // RAW AAC data
	#ifdef HIFOCUS
		config->bitRate = 0;
		config->bandWidth = 2000;
	#endif
		if (!faacEncSetConfiguration(faacHandle, config)) {
			printf("Error: Failed to set FAAC configuration\n");
			return -1;
		}
	}

	int g711_samples = g711_len;
	if (pcm_inbuf_len < g711_samples * sizeof(int16_t)) {
		printf("%s:%d Buffer memory overflow\n", __func__, __LINE__);
		return -1;
	}

	// G.711PCM
	if (is_alaw) {
		g711a_to_pcm(g711_buf, pcm_inbuf, g711_samples);
		//printf("Decoded G.711 A-law: %ld bytes -> %d g711_samples\n", g711_len, g711_samples);
	}
	else {
		g711u_to_pcm(g711_buf, pcm_inbuf, g711_samples);
		//printf("Decoded G.711 -law: %ld bytes -> %d g711_samples\n", g711_len, g711_samples);
	}
	//printf("FAAC encoder: input_samples=%lu, max_output_bytes=%lu\n", faacInSamples, faacMaxOutBytes);

	int pcm_samples = 0;
	int16_t* pcm_data = NULL;
	if (input_sample_rate == 8000) {
		// 8kHz -> 16kHz 
		pcm_samples = g711_samples * (SAMPLE_RATE / input_sample_rate); // 

		if (pcm_samples > pcm16k_buf_len) {
			printf("%s:%d Buffer memory overflow\n", __func__, __LINE__);
			return -1;
		}

		//printf("Resampling 8kHz -> 16kHz...\n");
		// 1
		resample_8k_to_16k(pcm_inbuf, pcm16k_buf, g711_samples);
		// 2
		// high_quality_resample_8k_to_16k(pcm_inbuf, pcm16k_buf, g711_samples);
		// 3
		// repeat_resample_8k_to_16k(pcm_inbuf, pcm16k_buf, g711_samples);

		//printf("Resampled: %d samples -> %d samples\n", g711_samples, pcm_samples);
		pcm_data = pcm16k_buf;
	}
	else if (input_sample_rate == 16000) {
		// 16kHz
		pcm_data = pcm_inbuf;
		pcm_samples = g711_samples;
		if (pcm_samples > pcm_inbuf_len) {
			printf("%s:%d Buffer memory overflow\n", __func__, __LINE__);
			return -1;
		}
		//printf("Input is already 16kHz, no resampling needed\n");
	}
	else {
		printf("Error: Unsupported input sample rate: %d Hz\n", input_sample_rate);
		return -1;
	}
	if (*(int*)&faacMaxOutBytes > aac16k_buf_len) {
		printf("%s:%d faacMaxOutBytes:%d > aac16k_buf_len:%d\n", __func__, __LINE__, faacMaxOutBytes, aac16k_buf_len);
		return -1;
	}

	int bytes_encoded = faacEncEncode(faacHandle,
		(int32_t*)(pcm_data),
		pcm_samples,
		aac16k_buf,
		aac16k_buf_len);
	if (bytes_encoded <= 0) {
		printf("%s:%d faacEncEncode fail, nRet=%d.\n", __func__, __LINE__, bytes_encoded);
		return -1;
	}

#if 0
	static FILE* faacTestFp = NULL;
	if (!faacTestFp) {
		faacTestFp = fopen("/var/cache/rtmp.aac", "wb");
	}

	if (faacTestFp && bytes_encoded > 0)
	{
		size_t written = fwrite(aac16k_buf, 1, bytes_encoded, faacTestFp);
		if (written != bytes_encoded) {
			printf("File write incomplete for frame\n");
		}
	}
#endif
	return bytes_encoded;
}
#endif

int LibRtmpsClient::SendAudioData(uchar *pData, unsigned int iLen, unsigned char iChannel, bool sample_rate_16k)
{
	if(!m_status)
	{
		printf("error m_status:%d \n", m_status);
		return -1;
	}
	if (!pData || iLen <= 0 || iLen != 512) {
		printf("%s:%d Invalid data\n",__func__,__LINE__);
		return -1;
	}
	int audioType = g_AudioManager.getAuidioInFormate(0);
#ifdef LIBACC
	if (!m_FaacBuff) {
		m_FaacBuff = (uint8_t*)malloc(8192);
		if (m_FaacBuff == NULL) {
			printf("malloc m_FaacBuff failed\n");
			return -1;
		}
		m_FaacBuffLen = 8192;
	}
	if (!m_PcmInBuff) {
		m_PcmInBuff = (short*)malloc(2048);
		if (m_PcmInBuff == NULL) {
			printf("malloc m_PcmInBuff failed\n");
			return -1;
		}
		m_PcmInBuffLen = 2048;
	}
	if (!m_Pcm16kBuff) {
		m_Pcm16kBuff = (short*)malloc(2048);
		if (m_Pcm16kBuff == NULL) {
			printf("malloc m_Pcm16kBuff failed\n");
			return -1;
		}
		m_Pcm16kBuffLen = 2048;
	}

	int faacLen = convert_g711_to_aac(AUDIO_FORMAT_G711a == audioType, 8000, pData, iLen, m_FaacBuff, m_FaacBuffLen, m_PcmInBuff, m_PcmInBuffLen, m_Pcm16kBuff, m_Pcm16kBuffLen);
	if (faacLen <= 0) {
		printf("convert_g711_to_aac fail\n");
		return -1;
	}
	/* 8k G.711 -> 16k PCM 512 FAAC */
	AudioTimestampResult audio_ts = calculate_audio_timestamp(m_time_manager, 512);
	int rvalue = LibRtmpSendAudio(m_RtmpHandle, 16000, m_FaacBuff + 7, faacLen - 7, rtmp_dts_ms_from_pts(audio_ts.pts));
#else
	AudioTimestampResult audio_ts = calculate_audio_timestamp(m_time_manager, (int64_t)(iLen / 2));
	int rvalue = LibRtmpSendAudio(m_RtmpHandle, 16000, pData, iLen, rtmp_dts_ms_from_pts(audio_ts.pts));
#endif
	if (rvalue != -1) {
		m_RtmpTimeout = time(NULL);
	}
	m_AudioTimestamp = rtmp_dts_ms_from_pts(audio_ts.pts);
	return 0;
}

int LibRtmpsClient::SendVideoData(uchar *pData, unsigned int iLen, unsigned char iChannel, unsigned char iStreamType, unsigned char FrameType)
{
	if(!m_status)
	{
		printf("error m_status:%d \n", m_status);
		return -1;
	}
	if (!pData || iLen <= 0) {
		printf("%s:%d Invalid data\n",__func__,__LINE__);
		return -1;
	}
	if(PACK_TYPE_FRAME_I == FrameType && m_waitIFreamFlag)
	{
		m_waitIFreamFlag = false;
	}

	if(m_waitIFreamFlag)
	{
		return -1;
	}
	int pos = 0,iHeadLen = 0,iFrameType = 0,frameType = 0;
	unsigned int iFrameLen = 0;
	pos = GetFrameHeadInfo(pData, iLen, &iFrameType, &iFrameLen, &iHeadLen);
	if(-1 == pos || iLen < 20 || iFrameLen == 0)
	{
		printf("%s:%d Invalid data\n",__func__,__LINE__);
		return -1;
	}

	VideoTimestampResult video_ts = calculate_video_timestamp(m_time_manager, FrameType == PACK_TYPE_FRAME_I);
	unsigned int dts_ms = rtmp_dts_ms_from_pts(video_ts.pts);
	int rvalue = LibRtmpSendVideo(m_RtmpHandle, FrameType==PACK_TYPE_FRAME_I, m_VideoFormat == CAPTURE_COMP_H265,pData+iHeadLen, iLen-iHeadLen, dts_ms);
	if (rvalue != -1) {
		m_RtmpTimeout = time(NULL);
	}
	m_VideoTimestamp = dts_ms;

	return 0;
}

void LibRtmpsClient::OnVideoData(int iChannel, uint iCodeType, CPacket *pPacket)
{
	PKT_HEAD_INFO *pPacketHead = (PKT_HEAD_INFO *)(pPacket->GetHeader());
	unsigned char * pBufSend = NULL;		
	
	for ( int iIndex = 0; iIndex < FRAME_MAX_NUM; iIndex++)
	{		 
		unsigned char ucFrameType = pPacketHead->FrameInfo[iIndex].FrameType;
		unsigned char ucFrameFlag = pPacketHead->FrameInfo[iIndex].FrameFlag;
		int iLocation = pPacketHead->FrameInfo[iIndex].FramePos;
		unsigned int usCFrameLength = pPacketHead->FrameInfo[iIndex].DataLength;
		unsigned int usFrameLength = pPacketHead->FrameInfo[iIndex].FrameLength; 	 
		if (PACK_TYPE_FRAME_NULL == ucFrameType)
		{
			break;
		}
		if (0 == usCFrameLength)
		{
			continue;
		}
		pBufSend = pPacket->GetBuffer();
		pBufSend += iLocation;
		if(PACK_TYPE_FRAME_AUDIO == ucFrameType)
		{	
			if (1 == m_MainAudio && 1 == m_SubAudio && m_StreamType != iCodeType)
			{
				continue;
			}
			int pos = 0,iHeadLen = 0,iFrameType = 0,frameType = 0;
			unsigned int iFrameLen = 0;
			if (PACK_CONTAIN_FRAME_HEADTRAIL == ucFrameType ||
				PACK_CONTAIN_FRAME_HEAD == ucFrameType)
			{
				pos = GetFrameHeadInfo(pBufSend, usCFrameLength, &iFrameType, &iFrameLen, &iHeadLen);
				if(-1 == pos || usCFrameLength < 20 || iFrameLen == 0){
					//printf("%s:%d Invalid data\n",__func__,__LINE__);
				}
			}
			
			if (PACK_CONTAIN_FRAME_HEADTRAIL == ucFrameType)
			{
				if (m_ptkBufAudio.Size() >= 512)
					m_ptkBufAudio.Reset();
				m_ptkBufAudio.Append(pBufSend+iHeadLen, usCFrameLength-iHeadLen);
			}
			else if (PACK_CONTAIN_FRAME_HEAD == ucFrameType)
			{
				if (m_ptkBufAudio.Size() >= 512)
					m_ptkBufAudio.Reset();
				m_ptkBufAudio.Append(pBufSend+iHeadLen, usCFrameLength-iHeadLen);
				continue;
			}
			else if (PACK_CONTAIN_FRAME_TRAIL == ucFrameType)
			{
				if (m_ptkBufAudio.Size() > 0)
				{
					m_ptkBufAudio.Append(pBufSend, usCFrameLength);
				}
				else 
				{
					tracepoint();
					_printd("streamtype[%d] length[%u] total[%u] type[%d]",
						iCodeType, usCFrameLength, usFrameLength, ucFrameType);
					m_ptkBufAudio.Reset();
					continue;
				}
			}
			else if (PACK_CONTAIN_FRAME_NONHT == ucFrameType)
			{
				if (m_ptkBufAudio.Size() > 0)
				{
					m_ptkBufAudio.Append(pBufSend, usCFrameLength);
					continue;
				}
				else
				{
					tracepoint();
					m_ptkBufAudio.Reset();
				}
			}
			//SendAudioDataG711AAC256*2
			if (m_ptkBufAudio.Size() < 512)
			{
				continue;
			}

			SendAudioData((uchar*)(m_ptkBufAudio.Buf()), m_ptkBufAudio.Size(), iChannel, m_SampleRate);
			continue;
		}
		
		//printf("iCodeType=%d,ucFrameType=%d,ucFrameFlag=%d,usCFrameLength=%d,usFrameLength=%d\n",iCodeType,ucFrameType,ucFrameFlag,usCFrameLength,usFrameLength);
		if (CHL_MAIN_T == iCodeType)
		{			
			if (PACK_CONTAIN_FRAME_HEADTRAIL == ucFrameFlag)
			{
				m_ptkBufVideo.Reset();
				m_ptkBufVideo.Append(pBufSend, usCFrameLength);
				SendVideoData((unsigned char*)m_ptkBufVideo.Buf(), m_ptkBufVideo.Size(), iChannel, iCodeType, ucFrameType);
				m_ptkBufVideo.Reset();
				continue;
			}
			else if (PACK_CONTAIN_FRAME_HEAD == ucFrameFlag)
			{
				m_ptkBufVideo.Reset();
				m_ptkBufVideo.Append(pBufSend, usCFrameLength);
				//_printd("Head addr[0x%X] len[%d] FrameType[%d]", pBufSend, m_ptkBufVideo.Size() ,ucFrameType);
				continue;
			}
			else if (PACK_CONTAIN_FRAME_TRAIL == ucFrameFlag)
			{
				if (m_ptkBufVideo.Size() > 0) {
					m_ptkBufVideo.Append(pBufSend, usCFrameLength);
					/*?*/
					SendVideoData((unsigned char*)m_ptkBufVideo.Buf(), m_ptkBufVideo.Size(), iChannel, iCodeType, ucFrameType);
					m_ptkBufVideo.Reset();
				} else {
					tracepoint();
					_printd("streamtype[%d] length[%u] total[%u] type[%d]",iCodeType, usCFrameLength, usFrameLength, ucFrameType);
					m_ptkBufVideo.Reset();
				}
				continue;
			}
			else if (PACK_CONTAIN_FRAME_NONHT == ucFrameFlag)
			{
				if (m_ptkBufVideo.Size() > 0) {
					m_ptkBufVideo.Append(pBufSend, usCFrameLength);
				} else {
					//_printd("NONHT Rtsp streamtype[%d] length[%lu] total[%lu] type[%d]",iCodeType, usCFrameLength, usFrameLength, ucFrameType);
					m_ptkBufVideo.Reset();
					
				}
				continue;
			}	
		} 
		else if (CHL_2END_T == iCodeType)
		{
			if (PACK_CONTAIN_FRAME_HEADTRAIL == ucFrameFlag)
			{
				m_ptkBufVideo.Reset();
				m_ptkBufVideo.Append(pBufSend, usCFrameLength);
				SendVideoData((unsigned char*)m_ptkBufVideo.Buf(), m_ptkBufVideo.Size(), iChannel, iCodeType, ucFrameType);
				m_ptkBufVideo.Reset(TRUE);
				continue;
			}
			else if (PACK_CONTAIN_FRAME_HEAD == ucFrameFlag)
			{
				m_ptkBufVideo.Reset();
				m_ptkBufVideo.Append(pBufSend, usCFrameLength);
				continue;
			}
			else if (PACK_CONTAIN_FRAME_TRAIL == ucFrameFlag)
			{
				if (m_ptkBufVideo.Size() > 0) {
					m_ptkBufVideo.Append(pBufSend, usCFrameLength);
					SendVideoData((unsigned char*)m_ptkBufVideo.Buf(), m_ptkBufVideo.Size(), iChannel, iCodeType, ucFrameType);
					m_ptkBufVideo.Reset(TRUE);
				} else {
					tracepoint();
					_printd("streamtype[%d] length[%u] total[%u] type[%d]",iCodeType, usCFrameLength, usFrameLength, ucFrameType);
					m_ptkBufVideo.Reset();
				}
				continue;
			}
			else if (PACK_CONTAIN_FRAME_NONHT == ucFrameFlag)
			{
				if (m_ptkBufVideo.Size() > 0) {
					m_ptkBufVideo.Append(pBufSend, usCFrameLength);
				} else {
					tracepoint();
					m_ptkBufVideo.Reset();
				}
			}
		}
	}
	return;
}

int LibRtmpsClient::ClearPacketList()
{
	CPacket* pPacket = NULL;
	
	m_mutex_list.Enter();
	while(m_packet_count > 0)
	{
		PACKET_LIST::iterator it = m_packet_list.begin();
		if (it == m_packet_list.end())
		{
			break;
		}
		pPacket = it->pPacket;
		m_packet_list.pop_front();
		pPacket->Release();
		m_packet_count--;
	}
	m_mutex_list.Leave();
	return 0;
}

void LibRtmpsClient::OnCapture(int iChannel, uint iStreamType, CPacket *pPacket)
{
	if(!m_status)
	{
		return;
	}
 if (!pPacket)
 {
 debugf("CRtspMedia::OnCapture : pPacket is NULL\n");
 return ;
 }
	
#if 1
	PACKET_CAPTURE packet_capture;
	packet_capture.chn = iChannel;
	packet_capture.pPacket = pPacket;
	packet_capture.dwStreamType = iStreamType;
	
	if (m_packet_count > 20)
	{
	 //debugf("CRtmpClientThread capture list is too large discard it, size:%d, chn:%d!type:%d\n", m_packet_count, iChannel, iStreamType);
	 ClearPacketList();
	 m_waitIFreamFlag = true;
	 return ;
	}

	m_mutex_list.Enter();
	pPacket->AddRef();
	m_packet_list.push_back(packet_capture);
	m_packet_count++;
	m_mutex_list.Leave();
#else
	pPacket->AddRef();
	if (iStreamType == CHL_MAIN_T || iStreamType == CHL_2END_T){
	 OnVideoData(iChannel, iStreamType, pPacket);
	}
	pPacket->Release();
#endif
}

bool LibRtmpsClient::StartMedia(uint dwStreamType)
{
	VD_BOOL bRet = VD_FALSE;
	ICapture *pCapture = ICapture::instance(0);
	if (NULL != pCapture)
	{
		_printd("Icapture::instance ok");
		pCapture->SetIFrame(dwStreamType);
		m_VideoFormat = pCapture->GetFormat(dwStreamType)->Compression;
		bRet = pCapture->Start(this, (CDevCapture::SIG_DEV_CAP_BUFFER)&LibRtmpsClient::OnCapture, DATA_MONITOR, dwStreamType);
	}else{
		_printd("Icapture::instance Error");
	}
	return bRet;
}

bool LibRtmpsClient::StopMedia(uint dwStreamType)
{
 VD_BOOL bRet = VD_FALSE;
 ICapture *pCapture = ICapture::instance(0);
 if (NULL != pCapture)
 {
 bRet = pCapture->Stop(this,(CDevCapture::SIG_DEV_CAP_BUFFER)&LibRtmpsClient::OnCapture, DATA_MONITOR,dwStreamType);
 }
	return bRet;
}

void LibRtmpsClient::ThreadProc()
{
	unsigned int times = 0;
	uint stream_type = 0;
	int channel = 0;
	char rtmpsUrl[512]={0};	
	unsigned long long timetick = 0;

	if (m_RtmpDelayed > 0) {
		sleep(m_RtmpDelayed);
		m_RtmpDelayed = 0;
	}
	m_AudioTimestamp = 0;
 m_VideoTimestamp = 0;
	m_RtmpTimeout = 0;
	m_waitIFreamFlag = true;
	m_RtmpHandle = NULL;

	while(m_bLoop)
	{
		times = time(NULL);
		CPacket* packet = NULL;
		m_mutex_list.Enter();
		if( m_packet_count > 0 )
		{			
			PACKET_LIST::iterator it = m_packet_list.begin();
			packet = it->pPacket;
			stream_type = it->dwStreamType;
			channel = it->chn;
			m_packet_list.pop_front();
			m_packet_count--;
		}
		m_mutex_list.Leave();
		if(packet)
		{
			if (m_status &&
				(stream_type == CHL_MAIN_T || stream_type == CHL_2END_T)){
				OnVideoData(channel, stream_type, packet);
			}
			packet->Release();
		}
		if(times != m_RtmpTime)
		{
			m_RtmpTime = times;
			if(!m_status && strnlen(m_RtmpUrl,sizeof(m_RtmpUrl)) > 0 && CheckNetworkStatus(m_RtmpUrl) == 0)
			{	
				if (!m_RtmpHandle) {
					m_RtmpHandle = LibRtmpStart(LIBRTMP_LOGWARNING);
				}
				if (m_RtmpHandle && !m_RtmpIsConnect && (times > m_RtmpTimeout+5)) {
					m_RtmpIsConnect = LibRtmpConnect(m_RtmpHandle, m_RtmpUrl);
					m_RtmpTimeout = times;
				}
				if(!m_RtmpHandle || !m_RtmpIsConnect){
					continue;
				}
				m_status = true;
				m_RtmpTimeout = times;
				memset(&m_time_sync, 0, sizeof(m_time_sync));
				if (m_time_manager) {
					rtmp_timestamp_manager_reset(m_time_manager);
				}
			}
			else
			{
				if(times > m_RtmpTimeout+5){
					m_status = false;
					m_RtmpTimeout = times;
					m_RtmpIsConnect = 0;
					memset(&m_time_sync, 0, sizeof(m_time_sync));
					if (m_time_manager) {
						rtmp_timestamp_manager_reset(m_time_manager);
					}
				}
			}	
		}
		usleep(100);
	}
	
	m_status = false;
	LibRtmpStop(m_RtmpHandle);
	m_RtmpHandle = NULL;
	m_RtmpIsConnect = 0;
}

void LibRtmpsClient::onConfigEncode(CConfigEncode& cConfigEncode, int& iRet)
{
	CONFIG_ENCODE &oldEncode = m_cCfgEncode.getConfig(0);
 CONFIG_ENCODE &newEncode = cConfigEncode.getConfig(0);

	m_MainFps = newEncode.dstMainFmt[0].vfFormat.nFPS;
	m_MainAudio = newEncode.dstMainFmt[0].bAudioEnable;
	
	m_SubFps = newEncode.dstExtraFmt[0].vfFormat.nFPS;
	m_SubAudio = newEncode.dstExtraFmt[0].bAudioEnable;

	if (m_MainFps <= 0 || m_SubFps <= 0)
	{
		printf("LibRtmpsClient:m_MainFps=%d, Please Check! \n", m_MainFps);
		m_MainFps = 25;
		m_SubFps = 25;
	}

	m_SampleRate = newEncode.dstMainFmt[0].afFormat.nFrequency;
	if (m_time_manager) {
		/* LibRtmpSendAudio(..., 16000, ...) 16kHz */
		rtmp_timestamp_manager_update_config(m_time_manager, (double)m_MainFps, 16000, 512);
	}
	m_cCfgEncode.update();
}

PATTERN_SINGLETON_IMPLEMENT(LibRtmpClient);

LibRtmpClient::LibRtmpClient():CThread("LibRtmpClient", 20, g_nLogicNum)
{
	m_status = false;
	m_waitIFreamFlag = true;
	m_packet_count = 0;
	m_RtmpIsConnect = 0;
	m_RtmpDelayed = 0;
	memset(m_RtmpUrl,0x00,sizeof(m_RtmpUrl));
	m_cCfgEncode.update();
	m_cCfgEncode.attach(this, ((TCONFIG_PROC)&LibRtmpClient::onConfigEncode));
	CONFIG_ENCODE& ConfigEncode = m_cCfgEncode.getConfig();
	m_MainFps = ConfigEncode.dstMainFmt[0].vfFormat.nFPS;
	m_MainAudio = ConfigEncode.dstMainFmt[0].bAudioEnable;
	m_SubFps = ConfigEncode.dstExtraFmt[0].vfFormat.nFPS;
	m_SubAudio = ConfigEncode.dstExtraFmt[0].bAudioEnable;
	m_SampleRate = ConfigEncode.dstMainFmt[0].afFormat.nFrequency;
	m_ptkBufVideo.Append(NULL, 10*1024);
	m_ptkBufVideo.Reset(); 
	m_ptkBufVideo.SetIncreaseSize(1024);
	m_ptkBufAudio.Reset(true);
	memset(&m_time_sync, 0, sizeof(m_time_sync));
#ifdef LIBACC
	faacHandle = NULL;
	faacInSamples = 0;
	faacMaxOutBytes = 0;

	m_FaacBuff = NULL;
	m_FaacBuffLen = 0;
	m_PcmInBuff = NULL;
	m_PcmInBuffLen = 0;
	m_Pcm16kBuff = NULL;
	m_Pcm16kBuffLen = 0;
#endif
#ifdef HIFOCUS
	m_RtmpDelayed = 60;
#endif
m_time_manager = rtmp_timestamp_manager_create();
	if (m_time_manager) {
		/* LibRtmpSendAudio(..., 16000, ...) 16kHz */
		rtmp_timestamp_manager_update_config(m_time_manager, (double)m_MainFps, 16000, 512);
	}
}

LibRtmpClient::~LibRtmpClient()
{
	m_cCfgEncode.detach(this, ((TCONFIG_PROC)&LibRtmpClient::onConfigEncode));
	m_ptkBufVideo.Reset();
	m_ptkBufAudio.Reset(true);
#ifdef LIBACC
	if (faacHandle) {
		faacEncClose((faacEncHandle)faacHandle);
		faacHandle = NULL;
	}
	if (m_FaacBuff) {
		free(m_FaacBuff);
		m_FaacBuff = NULL;
		m_FaacBuffLen = 0;
	}
	if (m_PcmInBuff) {
		free(m_PcmInBuff);
		m_PcmInBuff = NULL;
		m_PcmInBuffLen = 0;
	}
	if (m_Pcm16kBuff) {
		free(m_Pcm16kBuff);
		m_Pcm16kBuff = NULL;
		m_Pcm16kBuffLen = 0;
	}
#endif
	if(m_time_manager)
	{
		rtmp_timestamp_manager_destroy(m_time_manager);
	}
}


bool LibRtmpClient::Start(char *url, uint dwStreamType)
{
	if(NULL == url){
		return false;
	}
	strlcpy(m_RtmpUrl,url,sizeof(m_RtmpUrl));
	if(!CreateThread())
	{
		printf("CreateThread failed\n");
		return false;
	}
	m_StreamType = dwStreamType;
	StartMedia(dwStreamType);
	trace("######Start Rtmp Client Thread######\n");
	return true;
}

bool LibRtmpClient::Stop(bool bWaited, uint dwStreamType)
{	
	m_status = false;
	m_bLoop = false;
	DestroyThread(bWaited);
	ClearPacketList();
	StopMedia(dwStreamType);
	memset(&m_time_sync, 0, sizeof(m_time_sync));
	if(m_time_manager)
		rtmp_timestamp_manager_reset(m_time_manager);
	trace("######Stop Rtmp Client Thread######\n");
	return true;
}

uint64_t LibRtmpClient::get_boot_time_us() {
	struct timespec ts;

	// MONOTONIC
	if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
		return (uint64_t)ts.tv_sec * 1000000 + ts.tv_nsec / 1000;
	}
	return 0;
}

uint64_t LibRtmpClient::get_boot_time_ms_monotonic() {
	return get_boot_time_us() / 1000;
}

// ?
unsigned int LibRtmpClient::generate_timestamp(sync_context_t* ctx, int is_audio)
{
	uint64_t current_ms = get_boot_time_ms_monotonic();

	if (ctx->start_time == 0) {
		ctx->start_time = current_ms;
		ctx->base_timestamp = 0;
	}

	unsigned int timestamp = (current_ms - ctx->start_time);

	if (is_audio) {
		ctx->audio_timestamp = timestamp;
	}
	else {
		ctx->video_timestamp = timestamp;
	}

	return timestamp;
}

// ?
RTMPTimestampManager* rtmp_timestamp_manager_create() {
 RTMPTimestampManager* manager = (RTMPTimestampManager*)malloc(sizeof(RTMPTimestampManager));
 if (!manager) {
 return NULL;
 }
 
 memset(manager, 0, sizeof(RTMPTimestampManager));
 
 manager->audio_sample_rate = 16000;
 /* G.711 8k->16k 512 SendAudioData */
 manager->audio_samples_per_frame = 512;
 manager->video_frame_rate = 30.0;
 manager->sync_threshold_ms = 80;
 
 if (pthread_mutex_init(&manager->mutex, NULL) != 0) {
 free(manager);
 return NULL;
 }
 
 rtmp_timestamp_manager_reset(manager);
 return manager;
}

// ?
void rtmp_timestamp_manager_destroy(RTMPTimestampManager* manager) {
 if (manager) {
 pthread_mutex_destroy(&manager->mutex);
 free(manager);
 }
}

void rtmp_timestamp_manager_reset(RTMPTimestampManager* manager) {
 pthread_mutex_lock(&manager->mutex);
 
 manager->start_time_ms = get_current_time_ms();
 manager->audio_base_pts = 0;
 manager->video_base_pts = 0;
 manager->last_audio_pts = 0;
 manager->last_video_pts = 0;
 manager->audio_frame_count = 0;
 manager->video_frame_count = 0;
 manager->video_drop_count = 0;
 manager->audio_total_samples = 0;
 
 pthread_mutex_unlock(&manager->mutex);
}

void rtmp_timestamp_manager_update_config(RTMPTimestampManager* manager, double video_fps,
	int audio_sample_rate, int audio_samples_per_frame) {
	if (!manager) {
		return;
	}
	pthread_mutex_lock(&manager->mutex);
	if (video_fps > 0.0) {
		manager->video_frame_rate = video_fps;
	}
	if (audio_sample_rate > 0) {
		manager->audio_sample_rate = audio_sample_rate;
	}
	if (audio_samples_per_frame > 0) {
		manager->audio_samples_per_frame = audio_samples_per_frame;
	}
	pthread_mutex_unlock(&manager->mutex);
}

// ()
int64_t get_current_time_ms() {
 struct timespec ts;
 clock_gettime(CLOCK_MONOTONIC, &ts);
 return (int64_t)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

// ? PCM ? 1024/ 512/ 2 
AudioTimestampResult calculate_audio_timestamp(RTMPTimestampManager* manager, int64_t pcm_samples_this_packet) {
	AudioTimestampResult result = {0};

	pthread_mutex_lock(&manager->mutex);

	int64_t current_time = get_current_time_ms();
	int64_t elapsed_time = current_time - manager->start_time_ms;

	int64_t add = pcm_samples_this_packet;
	if (add <= 0) {
		add = manager->audio_samples_per_frame;
		if (add <= 0) {
			add = 512;
		}
	}

	manager->audio_total_samples += add;
	int64_t pts_media = (manager->audio_total_samples * 1000) / manager->audio_sample_rate;

	/* ? */
	if (llabs(pts_media - elapsed_time) > 300) {
		int64_t target_samples = (elapsed_time * manager->audio_sample_rate) / 1000;
		if (target_samples < 0) {
			target_samples = 0;
		}
		manager->audio_total_samples = target_samples;
		pts_media = (manager->audio_total_samples * 1000) / manager->audio_sample_rate;
	}

	int64_t final_pts = pts_media + manager->audio_base_pts;
	if (llabs(final_pts - elapsed_time) > 800) {
		manager->audio_base_pts = elapsed_time - pts_media;
		final_pts = elapsed_time;
	}

	manager->last_audio_pts = final_pts;
	manager->audio_frame_count++;

	result.pts = final_pts;
	result.elapsed_time = elapsed_time;

	pthread_mutex_unlock(&manager->mutex);

	return result;
}

// ?
void detect_frame_drops(RTMPTimestampManager* manager, int64_t current_pts) {
	if (manager->video_frame_count <= 0) {
		return;
	}
	double fps = manager->video_frame_rate > 0.0 ? manager->video_frame_rate : 25.0;
	int64_t expected_gap = (int64_t)(1000.0 / fps + 0.5);
	if (expected_gap < 1) {
		expected_gap = 1;
	}
	int64_t actual_gap = current_pts - manager->last_video_pts;
	if (actual_gap > expected_gap + expected_gap / 2) {
		int64_t dropped_frames = (actual_gap - expected_gap) / expected_gap;
		if (dropped_frames > 0) {
			manager->video_drop_count += dropped_frames;
		}
	}
}

/*
 * DTS last_audio VFR
 */
VideoTimestampResult calculate_video_timestamp(RTMPTimestampManager* manager, int is_key_frame) {
	VideoTimestampResult result = {0};
	(void)is_key_frame;

	pthread_mutex_lock(&manager->mutex);

	int64_t current_time = get_current_time_ms();
	int64_t elapsed_time = current_time - manager->start_time_ms;

	double fps = manager->video_frame_rate > 0.0 ? manager->video_frame_rate : 25.0;
	int64_t nominal_step = (int64_t)(1000.0 / fps + 0.5);
	if (nominal_step < 1) {
		nominal_step = 1;
	}

	int64_t hi = elapsed_time;
	if (manager->last_audio_pts > 0 && manager->audio_frame_count > 0) {
		int64_t audio_cap = manager->last_audio_pts + manager->sync_threshold_ms;
		if (hi > audio_cap) {
			hi = audio_cap;
		}
	}

	int64_t lo = 0;
	if (manager->video_frame_count > 0) {
		lo = manager->last_video_pts + nominal_step;
		if (lo < manager->last_video_pts + 1) {
			lo = manager->last_video_pts + 1;
		}
	}

	int64_t final_pts = (lo > hi) ? lo : hi;
	if (manager->video_frame_count > 0 && manager->last_audio_pts > 0 && manager->audio_frame_count > 0) {
		int64_t audio_cap = manager->last_audio_pts + manager->sync_threshold_ms;
		if (final_pts > audio_cap) {
			final_pts = audio_cap;
		}
		if (final_pts < manager->last_video_pts + 1) {
			final_pts = manager->last_video_pts + 1;
		}
	} else if (manager->video_frame_count == 0 && final_pts < 0) {
		final_pts = 0;
	}

	detect_frame_drops(manager, final_pts);

	result.frame_based_pts = (int64_t)((double)(manager->video_frame_count) * (1000.0 / fps));
	manager->last_video_pts = final_pts;
	manager->video_frame_count++;

	result.pts = final_pts;
	result.elapsed_time = elapsed_time;

	pthread_mutex_unlock(&manager->mutex);

	return result;
}

// ?
SyncCheckResult check_sync_status(RTMPTimestampManager* manager) {
 SyncCheckResult result = {0};
 
 pthread_mutex_lock(&manager->mutex);
 
 int64_t audio_video_diff = manager->last_audio_pts - manager->last_video_pts;
 int is_synced = (llabs(audio_video_diff) <= manager->sync_threshold_ms) ? 1 : 0;
 
 result.is_synced = is_synced;
 result.av_diff_ms = audio_video_diff;
 result.audio_frames = manager->audio_frame_count;
 result.video_frames = manager->video_frame_count;
 result.dropped_frames = manager->video_drop_count;
 
 pthread_mutex_unlock(&manager->mutex);
 
 return result;
}

void print_statistics(RTMPTimestampManager* manager) {
 SyncCheckResult sync_status = check_sync_status(manager);
 
 printf("=== RTMP? ===\n");
 printf(": %ld\n", sync_status.audio_frames);
 printf(": %ld\n", sync_status.video_frames);
 printf(": %ld\n", sync_status.dropped_frames);
 printf(": %ldms\n", sync_status.av_diff_ms);
 printf(": %s\n", sync_status.is_synced ? "" : "");
 printf("=====================\n");
}


#ifdef LIBACC
// G.711 A
void LibRtmpClient::g711a_to_pcm(const uint8_t* g711a_data, int16_t* pcm_data, int samples) {
	for (int i = 0; i < samples; i++) {
		pcm_data[i] = alaw_table[g711a_data[i]];
	}
}

// G.711 
void LibRtmpClient::g711u_to_pcm(const uint8_t* g711u_data, int16_t* pcm_data, int samples) {
	for (int i = 0; i < samples; i++) {
		pcm_data[i] = ulaw_table[g711u_data[i]];
	}
}

// 8kHz -> 16kHz
void LibRtmpClient::resample_8k_to_16k(const int16_t* input_8k, int16_t* output_16k, int input_samples) {
	for (int i = 0; i < input_samples - 1; i++) {
		int output_index = i * 2;
		output_16k[output_index] = input_8k[i]; // 
		// ?
		output_16k[output_index + 1] = (input_8k[i] + input_8k[i + 1]) / 2;
	}

	// ?
	if (input_samples > 0) {
		output_16k[(input_samples - 1) * 2] = input_8k[input_samples - 1];
		output_16k[(input_samples - 1) * 2 + 1] = input_8k[input_samples - 1];
	}
}

void LibRtmpClient::high_quality_resample_8k_to_16k(const int16_t* input_8k, int16_t* output_16k, int input_samples) {
	if (input_samples < 2) {
		for (int i = 0; i < input_samples * 2; i++) {
			output_16k[i] = input_8k[i / 2];
		}
		return;
	}

	for (int i = 0; i < input_samples * 2; i++) {
		float input_pos = i / 2.0f;
		int input_index = (int)input_pos;
		float frac = input_pos - input_index;

		if (input_index < input_samples - 1) {
			output_16k[i] = (int16_t)(input_8k[input_index] * (1.0f - frac) +
				input_8k[input_index + 1] * frac);
		}
		else {
			// ?
			output_16k[i] = input_8k[input_index];
		}
	}
}

int LibRtmpClient::convert_g711_to_aac(bool is_alaw, unsigned int input_sample_rate, unsigned char* g711_buf, unsigned int g711_len,
	unsigned char* aac16k_buf, const unsigned int aac16k_buf_len, short* pcm_inbuf, const unsigned int pcm_inbuf_len,
	short* pcm16k_buf, const unsigned int pcm16k_buf_len)
{
	// FAAC
	if (!faacHandle)
	{
		faacHandle = faacEncOpen(SAMPLE_RATE, 1, &faacInSamples, &faacMaxOutBytes);
		if (!faacHandle) {
			printf("Error: Failed to open FAAC encoder\n");
			return -1;
		}

		faacEncConfigurationPtr config = faacEncGetCurrentConfiguration(faacHandle);
		config->inputFormat = FAAC_INPUT_16BIT;
		config->mpegVersion = MPEG4;
		config->aacObjectType = LOW;
		config->allowMidside = 1;
		config->useLfe = 0;
		config->useTns = 1;
		config->bitRate = 64000; // 64 kbps
		config->bandWidth = 8000; // 8 kHz bandwidth
		config->quantqual = 100;

		config->outputFormat = 1; // RAW AAC data
	#ifdef HIFOCUS
		config->bitRate = 0;
		config->bandWidth = 2000;
	#endif
		if (!faacEncSetConfiguration(faacHandle, config)) {
			printf("Error: Failed to set FAAC configuration\n");
			return -1;
		}
	}

	int g711_samples = g711_len;
	if (pcm_inbuf_len < g711_samples * sizeof(int16_t)) {
		printf("%s:%d Buffer memory overflow\n", __func__, __LINE__);
		return -1;
	}

	// G.711PCM
	if (is_alaw) {
		g711a_to_pcm(g711_buf, pcm_inbuf, g711_samples);
		//printf("Decoded G.711 A-law: %ld bytes -> %d g711_samples\n", g711_len, g711_samples);
	}
	else {
		g711u_to_pcm(g711_buf, pcm_inbuf, g711_samples);
		//printf("Decoded G.711 -law: %ld bytes -> %d g711_samples\n", g711_len, g711_samples);
	}
	//printf("FAAC encoder: input_samples=%lu, max_output_bytes=%lu\n", faacInSamples, faacMaxOutBytes);

	int pcm_samples = 0;
	int16_t* pcm_data = NULL;
	if (input_sample_rate == 8000) {
		// 8kHz -> 16kHz 
		pcm_samples = g711_samples * (SAMPLE_RATE / input_sample_rate); // 

		if (pcm_samples > pcm16k_buf_len) {
			printf("%s:%d Buffer memory overflow\n", __func__, __LINE__);
			return -1;
		}

		//printf("Resampling 8kHz -> 16kHz...\n");
		// 1
		resample_8k_to_16k(pcm_inbuf, pcm16k_buf, g711_samples);
		// 2
		// high_quality_resample_8k_to_16k(pcm_inbuf, pcm16k_buf, g711_samples);
		// 3
		// repeat_resample_8k_to_16k(pcm_inbuf, pcm16k_buf, g711_samples);

		//printf("Resampled: %d samples -> %d samples\n", g711_samples, pcm_samples);
		pcm_data = pcm16k_buf;
	}
	else if (input_sample_rate == 16000) {
		// 16kHz
		pcm_data = pcm_inbuf;
		pcm_samples = g711_samples;
		if (pcm_samples > pcm_inbuf_len) {
			printf("%s:%d Buffer memory overflow\n", __func__, __LINE__);
			return -1;
		}
		//printf("Input is already 16kHz, no resampling needed\n");
	}
	else {
		printf("Error: Unsupported input sample rate: %d Hz\n", input_sample_rate);
		return -1;
	}
	if (*(int*)&faacMaxOutBytes > aac16k_buf_len) {
		printf("%s:%d faacMaxOutBytes:%d > aac16k_buf_len:%d\n", __func__, __LINE__, faacMaxOutBytes, aac16k_buf_len);
		return -1;
	}

	int bytes_encoded = faacEncEncode(faacHandle,
		(int32_t*)(pcm_data),
		pcm_samples,
		aac16k_buf,
		aac16k_buf_len);
	if (bytes_encoded <= 0) {
		printf("%s:%d faacEncEncode fail, nRet=%d.\n", __func__, __LINE__, bytes_encoded);
		return -1;
	}

#if 0
	static FILE* faacTestFp = NULL;
	if (!faacTestFp) {
		faacTestFp = fopen("/var/cache/rtmp.aac", "wb");
	}

	if (faacTestFp && bytes_encoded > 0)
	{
		size_t written = fwrite(aac16k_buf, 1, bytes_encoded, faacTestFp);
		if (written != bytes_encoded) {
			printf("File write incomplete for frame\n");
		}
	}
#endif
	return bytes_encoded;
}
#endif

int LibRtmpClient::SendAudioData(uchar *pData, unsigned int iLen, unsigned char iChannel, bool sample_rate_16k)
{
	if(!m_status)
	{
		printf("error m_status:%d \n", m_status);
		return -1;
	}
	if (!pData || iLen <= 0 || iLen != 512) {
		printf("%s:%d Invalid data\n",__func__,__LINE__);
		return -1;
	}
	int audioType = g_AudioManager.getAuidioInFormate(0);
#ifdef LIBACC
	if (!m_FaacBuff) {
		m_FaacBuff = (uint8_t*)malloc(8192);
		if (m_FaacBuff == NULL) {
			printf("malloc m_FaacBuff failed\n");
			return -1;
		}
		m_FaacBuffLen = 8192;
	}
	if (!m_PcmInBuff) {
		m_PcmInBuff = (short*)malloc(2048);
		if (m_PcmInBuff == NULL) {
			printf("malloc m_PcmInBuff failed\n");
			return -1;
		}
		m_PcmInBuffLen = 2048;
	}
	if (!m_Pcm16kBuff) {
		m_Pcm16kBuff = (short*)malloc(2048);
		if (m_Pcm16kBuff == NULL) {
			printf("malloc m_Pcm16kBuff failed\n");
			return -1;
		}
		m_Pcm16kBuffLen = 2048;
	}
	int faacLen = convert_g711_to_aac(AUDIO_FORMAT_G711a == audioType, 8000, pData, iLen, m_FaacBuff, m_FaacBuffLen, m_PcmInBuff, m_PcmInBuffLen, m_Pcm16kBuff, m_Pcm16kBuffLen);
	if (faacLen <= 0) {
		printf("convert_g711_to_aac fail\n");
		return -1;
	}
	AudioTimestampResult audio_ts = calculate_audio_timestamp(m_time_manager, 512);
	int rvalue = LibRtmpSendAudio(m_RtmpHandle, 16000, m_FaacBuff + 7, faacLen - 7, rtmp_dts_ms_from_pts(audio_ts.pts));
#else
	AudioTimestampResult audio_ts = calculate_audio_timestamp(m_time_manager, (int64_t)(iLen / 2));
	int rvalue = LibRtmpSendAudio(m_RtmpHandle, 16000, pData, iLen, rtmp_dts_ms_from_pts(audio_ts.pts));
#endif
	if (rvalue != -1) {
		m_RtmpTimeout = time(NULL);
	}
	m_AudioTimestamp = rtmp_dts_ms_from_pts(audio_ts.pts);

	return 0;
}

int LibRtmpClient::SendVideoData(uchar *pData, unsigned int iLen, unsigned char iChannel, unsigned char iStreamType, unsigned char FrameType)
{
	if(!m_status)
	{
		printf("error m_status:%d \n", m_status);
		return -1;
	}
	if (!pData || iLen <= 0) {
		printf("%s:%d Invalid data\n",__func__,__LINE__);
		return -1;
	}
	if(PACK_TYPE_FRAME_I == FrameType && m_waitIFreamFlag)
	{
		m_waitIFreamFlag = false;
	}

	if(m_waitIFreamFlag)
	{
		return -1;
	}
	int pos = 0,iHeadLen = 0,iFrameType = 0,frameType = 0;
	unsigned int iFrameLen = 0;
	pos = GetFrameHeadInfo(pData, iLen, &iFrameType, &iFrameLen, &iHeadLen);
	if(-1 == pos || iLen < 20 || iFrameLen == 0)
	{
		printf("%s:%d Invalid data\n",__func__,__LINE__);
		return -1;
	}
	VideoTimestampResult video_ts = calculate_video_timestamp(m_time_manager, FrameType==PACK_TYPE_FRAME_I);
	unsigned int dts_ms = rtmp_dts_ms_from_pts(video_ts.pts);
	int rvalue = LibRtmpSendVideo(m_RtmpHandle, FrameType==PACK_TYPE_FRAME_I, m_VideoFormat == CAPTURE_COMP_H265,pData+iHeadLen, iLen-iHeadLen, dts_ms);
	if(rvalue != -1){
		m_RtmpTimeout = time(NULL);
	}
	m_VideoTimestamp = dts_ms;

	return 0;
}

void LibRtmpClient::OnVideoData(int iChannel, uint iCodeType, CPacket *pPacket)
{
	PKT_HEAD_INFO *pPacketHead = (PKT_HEAD_INFO *)(pPacket->GetHeader());
	unsigned char * pBufSend = NULL;		
		
	for ( int iIndex = 0; iIndex < FRAME_MAX_NUM; iIndex++)
	{		 
		unsigned char ucFrameType = pPacketHead->FrameInfo[iIndex].FrameType;
		unsigned char ucFrameFlag = pPacketHead->FrameInfo[iIndex].FrameFlag;
		int iLocation = pPacketHead->FrameInfo[iIndex].FramePos;
		unsigned int usCFrameLength = pPacketHead->FrameInfo[iIndex].DataLength;
		unsigned int usFrameLength = pPacketHead->FrameInfo[iIndex].FrameLength; 	 
		if (PACK_TYPE_FRAME_NULL == ucFrameType)
		{
			break;
		}

 if (0 == usCFrameLength)
 {
 continue;
 }
		pBufSend = pPacket->GetBuffer();
		pBufSend += iLocation;
		if(PACK_TYPE_FRAME_AUDIO == ucFrameType)
		{	
			if (1 == m_MainAudio && 1 == m_SubAudio && m_StreamType != iCodeType)
			{
				continue;
			}
		
			int pos = 0,iHeadLen = 0,iFrameType = 0,frameType = 0;
			unsigned int iFrameLen = 0;
			if (PACK_CONTAIN_FRAME_HEADTRAIL == ucFrameType ||
				PACK_CONTAIN_FRAME_HEAD == ucFrameType)
			{
				pos = GetFrameHeadInfo(pBufSend, usCFrameLength, &iFrameType, &iFrameLen, &iHeadLen);
				if(-1 == pos || usCFrameLength < 20 || iFrameLen == 0){
					//printf("%s:%d Invalid data\n",__func__,__LINE__);
				}
			}
			if (PACK_CONTAIN_FRAME_HEADTRAIL == ucFrameType)
			{
				if (m_ptkBufAudio.Size() >= 512)
					m_ptkBufAudio.Reset();
				m_ptkBufAudio.Append(pBufSend+iHeadLen, usCFrameLength-iHeadLen);
			}
			else if (PACK_CONTAIN_FRAME_HEAD == ucFrameType)
			{
				if (m_ptkBufAudio.Size() >= 512)
					m_ptkBufAudio.Reset();
				m_ptkBufAudio.Append(pBufSend+iHeadLen, usCFrameLength-iHeadLen);
				continue;
			}
			else if (PACK_CONTAIN_FRAME_TRAIL == ucFrameType)
			{
				if (m_ptkBufAudio.Size() > 0)
				{
					m_ptkBufAudio.Append(pBufSend, usCFrameLength);
				}
				else 
				{
					tracepoint();
					_printd("streamtype[%d] length[%u] total[%u] type[%d]",
						iCodeType, usCFrameLength, usFrameLength, ucFrameType);
					m_ptkBufAudio.Reset();
					continue;
				}
			}
			else if (PACK_CONTAIN_FRAME_NONHT == ucFrameType)
			{
				if (m_ptkBufAudio.Size() > 0)
				{
					m_ptkBufAudio.Append(pBufSend, usCFrameLength);
					continue;
				}
				else
				{
					tracepoint();
					m_ptkBufAudio.Reset();
				}
			}
			//SendAudioDataG711AAC256*2
			if (m_ptkBufAudio.Size() < 512)
			{
				continue;
			}
			
			SendAudioData((uchar*)(m_ptkBufAudio.Buf()), m_ptkBufAudio.Size(), iChannel, m_SampleRate);
			continue;
		}
		
		//printf("iCodeType=%d,ucFrameType=%d,ucFrameFlag=%d,usCFrameLength=%d,usFrameLength=%d\n",iCodeType,ucFrameType,ucFrameFlag,usCFrameLength,usFrameLength);
		if (CHL_MAIN_T == iCodeType)
		{			
			if (PACK_CONTAIN_FRAME_HEADTRAIL == ucFrameFlag)
			{
				m_ptkBufVideo.Reset();
				m_ptkBufVideo.Append(pBufSend, usCFrameLength);
				SendVideoData((unsigned char*)m_ptkBufVideo.Buf(), m_ptkBufVideo.Size(), iChannel, iCodeType, ucFrameType);
				m_ptkBufVideo.Reset();
				continue;
			}
			else if (PACK_CONTAIN_FRAME_HEAD == ucFrameFlag)
			{
				m_ptkBufVideo.Reset();
				m_ptkBufVideo.Append(pBufSend, usCFrameLength);
				//_printd("Head addr[0x%X] len[%d] FrameType[%d]", pBufSend, m_ptkBufVideo.Size() ,ucFrameType);
				continue;
			}
			else if (PACK_CONTAIN_FRAME_TRAIL == ucFrameFlag)
			{
				if (m_ptkBufVideo.Size() > 0) {
					m_ptkBufVideo.Append(pBufSend, usCFrameLength);
					/*?*/
					SendVideoData((unsigned char*)m_ptkBufVideo.Buf(), m_ptkBufVideo.Size(), iChannel, iCodeType, ucFrameType);
					m_ptkBufVideo.Reset();
				} else {
					tracepoint();
					_printd("streamtype[%d] length[%u] total[%u] type[%d]",iCodeType, usCFrameLength, usFrameLength, ucFrameType);
					m_ptkBufVideo.Reset();
				}
				continue;
			}
			else if (PACK_CONTAIN_FRAME_NONHT == ucFrameFlag)
			{
				if (m_ptkBufVideo.Size() > 0) {
					m_ptkBufVideo.Append(pBufSend, usCFrameLength);
				} else {
					//_printd("NONHT Rtsp streamtype[%d] length[%lu] total[%lu] type[%d]",iCodeType, usCFrameLength, usFrameLength, ucFrameType);
					m_ptkBufVideo.Reset();
					
				}
				continue;
			}	
		} 
		else if (CHL_2END_T == iCodeType)
		{
			if (PACK_CONTAIN_FRAME_HEADTRAIL == ucFrameFlag)
			{
				m_ptkBufVideo.Reset();
				m_ptkBufVideo.Append(pBufSend, usCFrameLength);
				SendVideoData((unsigned char*)m_ptkBufVideo.Buf(), m_ptkBufVideo.Size(), iChannel, iCodeType, ucFrameType);
				m_ptkBufVideo.Reset(TRUE);
				continue;
			}
			else if (PACK_CONTAIN_FRAME_HEAD == ucFrameFlag)
			{
				m_ptkBufVideo.Reset();
				m_ptkBufVideo.Append(pBufSend, usCFrameLength);
				continue;
			}
			else if (PACK_CONTAIN_FRAME_TRAIL == ucFrameFlag)
			{
				if (m_ptkBufVideo.Size() > 0) {
					m_ptkBufVideo.Append(pBufSend, usCFrameLength);
					SendVideoData((unsigned char*)m_ptkBufVideo.Buf(), m_ptkBufVideo.Size(), iChannel, iCodeType, ucFrameType);
					m_ptkBufVideo.Reset(TRUE);
				} else {
					tracepoint();
					_printd("streamtype[%d] length[%u] total[%u] type[%d]",iCodeType, usCFrameLength, usFrameLength, ucFrameType);
					m_ptkBufVideo.Reset();
				}
				continue;
			}
			else if (PACK_CONTAIN_FRAME_NONHT == ucFrameFlag)
			{
				if (m_ptkBufVideo.Size() > 0) {
					m_ptkBufVideo.Append(pBufSend, usCFrameLength);
				} else {
					tracepoint();
					m_ptkBufVideo.Reset();
				}
			}
		}
	}
	return;
}

int LibRtmpClient::ClearPacketList()
{
	CPacket* pPacket = NULL;
	
	m_mutex_list.Enter();
	while(m_packet_count > 0)
	{
		PACKET_LIST::iterator it = m_packet_list.begin();
		if (it == m_packet_list.end())
		{
			break;
		}
		pPacket = it->pPacket;
		m_packet_list.pop_front();
		pPacket->Release();
		m_packet_count--;
	}
	m_mutex_list.Leave();
	return 0;
}

void LibRtmpClient::OnCapture(int iChannel, uint iStreamType, CPacket *pPacket)
{
	if(!m_status)
	{
		return;
	}
 if (!pPacket)
 {
 debugf("CRtspMedia::OnCapture : pPacket is NULL\n");
 return ;
 }
#if 1
	PACKET_CAPTURE packet_capture;
	packet_capture.chn = iChannel;
	packet_capture.pPacket = pPacket;
	packet_capture.dwStreamType = iStreamType;
	
	if (m_packet_count > 60)
	{
	 //debugf("CRtmpClientThread capture list is too large discard it, size:%d, chn:%d!type:%d\n", m_packet_count, iChannel, iStreamType);
	 ClearPacketList();
	 m_waitIFreamFlag = true;
	 return ;
	}

	m_mutex_list.Enter();
	pPacket->AddRef();
	m_packet_list.push_back(packet_capture);
	m_packet_count++;
	m_mutex_list.Leave();
#else
	pPacket->AddRef();
	if (iStreamType == CHL_MAIN_T || iStreamType == CHL_2END_T){
	 OnVideoData(iChannel, iStreamType, pPacket);
	}
	pPacket->Release();
#endif
}

bool LibRtmpClient::StartMedia(uint dwStreamType)
{
	VD_BOOL bRet = VD_FALSE;
	ICapture *pCapture = ICapture::instance(0);
	if (NULL != pCapture)
	{
		_printd("Icapture::instance ok");
		pCapture->SetIFrame(dwStreamType);
		m_VideoFormat = pCapture->GetFormat(dwStreamType)->Compression;
		bRet = pCapture->Start(this, (CDevCapture::SIG_DEV_CAP_BUFFER)&LibRtmpClient::OnCapture, DATA_MONITOR, dwStreamType);
	}else{
		_printd("Icapture::instance Error");
	}
	return bRet;
}

bool LibRtmpClient::StopMedia(uint dwStreamType)
{
 VD_BOOL bRet = VD_FALSE;
 ICapture *pCapture = ICapture::instance(0);
 if (NULL != pCapture)
 {
 bRet = pCapture->Stop(this,(CDevCapture::SIG_DEV_CAP_BUFFER)&LibRtmpClient::OnCapture, DATA_MONITOR,dwStreamType);
 }
	return bRet;
}

void LibRtmpClient::ThreadProc()
{
	unsigned int times = 0;
	uint stream_type = 0;
	int channel = 0;
	char rtmpsUrl[512] = { 0 };
	unsigned long long timetick = 0;

	if (m_RtmpDelayed > 0) {
		sleep(m_RtmpDelayed);
		m_RtmpDelayed = 0;
	}
	m_AudioTimestamp = 0;
 m_VideoTimestamp = 0;
	m_RtmpTimeout = 0;
	m_waitIFreamFlag = true;
	m_RtmpHandle = NULL;
#ifdef HIFOCUS
	int OKAudio = 1;
	int FailureAudio = 1;
#endif
	while(m_bLoop)
	{
		times = time(NULL);
		CPacket* packet = NULL;
		m_mutex_list.Enter();
		if( m_packet_count > 0 )
		{			
			PACKET_LIST::iterator it = m_packet_list.begin();
			packet = it->pPacket;
			stream_type = it->dwStreamType;
			channel = it->chn;
			m_packet_list.pop_front();
			m_packet_count--;
		}
		m_mutex_list.Leave();
		if(packet)
		{
			if (m_status &&
				(stream_type == CHL_MAIN_T || stream_type == CHL_2END_T)){
				OnVideoData(channel, stream_type, packet);
			}
			packet->Release();
		}
		if(times != m_RtmpTime)
		{
			m_RtmpTime = times;
			if(!m_status && strnlen(m_RtmpUrl,sizeof(m_RtmpUrl)) > 0 && CheckNetworkStatus(m_RtmpUrl) == 0)
			{	
				if (!m_RtmpHandle) {
					m_RtmpHandle = LibRtmpStart(LIBRTMP_LOGWARNING);
				}
				if (m_RtmpHandle && !m_RtmpIsConnect && (times > m_RtmpTimeout+5)) {
					m_RtmpIsConnect = LibRtmpConnect(m_RtmpHandle, m_RtmpUrl);
					m_RtmpTimeout = times;
				}
				if(!m_RtmpHandle || !m_RtmpIsConnect){
					continue;
				}
				m_status = true;
				m_RtmpTimeout = times;
				memset(&m_time_sync, 0, sizeof(m_time_sync));
				rtmp_timestamp_manager_reset(m_time_manager);
			}
			else
			{
				if(times > m_RtmpTimeout+7){
					m_status = false;
					m_RtmpTimeout = times;
					m_RtmpIsConnect = 0;
					memset(&m_time_sync, 0, sizeof(m_time_sync));
					rtmp_timestamp_manager_reset(m_time_manager);
				}
			}	
		}
		usleep(100);
	}
	
	m_status = false;
	LibRtmpStop(m_RtmpHandle);
	m_RtmpHandle = NULL;
	m_RtmpIsConnect = 0;
}

void LibRtmpClient::onConfigEncode(CConfigEncode& cConfigEncode, int& iRet)
{
	CONFIG_ENCODE &oldEncode = m_cCfgEncode.getConfig(0);
 CONFIG_ENCODE &newEncode = cConfigEncode.getConfig(0);

	m_MainFps = newEncode.dstMainFmt[0].vfFormat.nFPS;
	m_MainAudio = newEncode.dstMainFmt[0].bAudioEnable;
	
	m_SubFps = newEncode.dstExtraFmt[0].vfFormat.nFPS;
	m_SubAudio = newEncode.dstExtraFmt[0].bAudioEnable;

	if (m_MainFps <= 0 || m_SubFps <= 0)
	{
		printf("LibRtmpsClient:m_MainFps=%d, Please Check! \n", m_MainFps);
		m_MainFps = 25;
		m_SubFps = 25;
	}

	m_SampleRate = newEncode.dstMainFmt[0].afFormat.nFrequency;
	if (m_time_manager) {
		/* LibRtmpSendAudio(..., 16000, ...) 16kHz */
		rtmp_timestamp_manager_update_config(m_time_manager, (double)m_MainFps, 16000, 512);
	}
	m_cCfgEncode.update();
}

