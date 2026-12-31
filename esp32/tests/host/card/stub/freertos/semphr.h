#pragma once
typedef void *SemaphoreHandle_t;
#define xSemaphoreCreateRecursiveMutex() ((void *)1)
#define xSemaphoreTakeRecursive(a, b) ((void)(a))
#define xSemaphoreGiveRecursive(a) ((void)(a))
