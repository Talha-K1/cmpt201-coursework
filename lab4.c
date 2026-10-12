
#define _DEFAULT_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

struct header {
  uint64_t size;
  struct header *next;
};

int main(void) {
  // Increase heap by 256 bytes
  void *start = sbrk(256);

  if (start == (void *)-1) {
    return 1;
  }

  // Create two blocks, 128 bytes apart
  struct header *first = (struct header *)start;
  struct header *second = (struct header *)((char *)start + 128);

  // Initialize headers
  first->size = 128;
  first->next = NULL;

  second->size = 128;
  second->next = first;

  // Find the data after each header
  unsigned char *data1 = (unsigned char *)first + sizeof(struct header);
  unsigned char *data2 = (unsigned char *)second + sizeof(struct header);

  int data_size = 128 - sizeof(struct header);

  // Initialize data to 0 and 1
  for (int i = 0; i < data_size; i++) {
    data1[i] = 0;
    data2[i] = 1;
  }

  char buf[100];
  int n;

  // Print block addresses
  n = snprintf(buf, sizeof(buf), "first block:     %p\n", (void *)first);
  write(STDOUT_FILENO, buf, n);

  n = snprintf(buf, sizeof(buf), "second block:    %p\n", (void *)second);
  write(STDOUT_FILENO, buf, n);

  // Print header values
  n = snprintf(buf, sizeof(buf), "first block size: %lu\n", (unsigned long)first->size);
  write(STDOUT_FILENO, buf, n);

  n = snprintf(buf, sizeof(buf), "first block next: %p\n", (void *)first->next);
  write(STDOUT_FILENO, buf, n);

  n = snprintf(buf, sizeof(buf), "second block size: %lu\n", (unsigned long)second->size);
  write(STDOUT_FILENO, buf, n);

  n = snprintf(buf, sizeof(buf), "second block next: %p\n", (void *)second->next);
  write(STDOUT_FILENO, buf, n);

  // Print each byte in the first block
  for (int i = 0; i < data_size; i++) {
    n = snprintf(buf, sizeof(buf), "%u\n", (unsigned int)data1[i]);
    write(STDOUT_FILENO, buf, n);
  }

  // Print each byte in the second block
  for (int i = 0; i < data_size; i++) {
    n = snprintf(buf, sizeof(buf), "%u\n", (unsigned int)data2[i]);
    write(STDOUT_FILENO, buf, n);
  }

  return 0;
}
