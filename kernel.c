typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
typedef uint32_t size_t;

extern char __bss[], __bss_end[], __stack_top[];

void *memset(void *buf, char c, size_t n) {
  uint8_t *p = (uint8_t *)buf;

  while (n--) {
    *(p++) = c;
  }

  return buf;
}

void kernel_main(void) { 
  memset(__bss, 0, (size_t) __bss_end  - (size_t) __bss);
  for (;;);
}

__attribute__((section(".text.boot")))  // .text.boot 섹션에 아래 함수 배치
__attribute__((naked))  // 함수 프롤로그, 에필로그 생략
void boot(void){
  __asm__ __volatile__(
      "mv sp, %[stack_top]\n" // Set the stack pointer
      "j kernel_main\n"       // Jump to the kernel main function
      :
      : [stack_top] "r" (__stack_top) // Pass the stack top address as %[stack_top] 
  );
}
