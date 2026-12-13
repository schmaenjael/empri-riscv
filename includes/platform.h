#ifndef PLATFORM_H
#define PLATFORM_H

// Initialize the devices of the platform. Each platform has its own
// implementation file in src/kernel/platform/. The Makefile selects one.
void platform_init(void);

#endif // PLATFORM_H
