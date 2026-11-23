
/**
    PIN config for UART

    @note For pinmux_init() with PIN_FUNC_UART.
*/
#define PIN_UART_CFG_NONE               0x0

#define PIN_UART_CFG_UART_1             0x1          ///< UART_1  (P_GPIO[23..24])

#define PIN_UART_CFG_UART2_1            0x10         ///< UART2_1 (P_GPIO[17..18]) RTSCTS (P_GPIO[19..20]) DIROE (P_GPIO[19])
#define PIN_UART_CFG_UART2_2            0x20         ///< UART2_2 (C_GPIO[17..18]) RTSCTS (C_GPIO[15..16]) DIROE (C_GPIO[16])
#define PIN_UART_CFG_UART2_3            0x40         ///< UART2_3 (P_GPIO[0..1]) RTSCTS (P_GPIO[2..3]) DIROE (P_GPIO[2])
#define PIN_UART_CFG_UART2_4            0x80         ///< UART2_4 (D_GPIO[5..6])
#define PIN_UART_CFG_UART2_5            0x100         ///< UART2_5 (D_GPIO[3..4])
#define PIN_UART_CFG_UART2_6            0x200         ///< UART2_6 (P_GPIO[21..22])

#define PIN_UART_CFG_UART3_1            0x1000        ///< UART3_1 (DSI_GPIO[0..1]) RTSCTS (DSI_GPIO[2..3]) DIROE (DSI_GPIO[2])
#define PIN_UART_CFG_UART3_2            0x2000        ///< UART3_2 (C_GPIO[23..24]) RTSCTS (C_GPIO[21..22]) DIROE (C_GPIO[22])
#define PIN_UART_CFG_UART3_3            0x4000        ///< UART3_3 (P_GPIO[4..5]) RTSCTS (P_GPIO[6..7]) DIROE (P_GPIO[6])
#define PIN_UART_CFG_UART3_4            0x8000        ///< UART3_4 (S_GPIO[0..1])
#define PIN_UART_CFG_UART3_5            0x10000       ///< UART3_5 (S_GPIO[4..5])

#define PIN_UART_CFG_UART2_RTSCTS       0x100000
#define PIN_UART_CFG_UART2_DIROE        0x200000

#define PIN_UART_CFG_UART3_RTSCTS       0x400000
#define PIN_UART_CFG_UART3_DIROE        0x800000

/**
    PIN config for CSI
