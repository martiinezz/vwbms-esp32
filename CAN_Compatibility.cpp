#include "CAN_Compatibility.h"

#ifdef Can0
#undef Can0
#endif

ESP32_FlexCAN Can0(CAN0);
