#define REG32(x) (*((volatile unsigned int *)x))

#define UART_BASE_ADDR 0xb8002000
int putchar(int c) {
	while ((REG32((UART_BASE_ADDR+0x14)) & 0x20000000) == 0);
	REG32(UART_BASE_ADDR) = c<<24;

	if (c == '\n')
		REG32(UART_BASE_ADDR) = '\r'<<24;

	return c;
}
