#include <cstddef>
#include <caver/core/BindingValue.h>
#include <caver/scene/CameraController.h>
using Caver::BindingValue;
using Caver::CameraController;
#if defined(CAVER_SDK_STOCK_1413_ARMV7_CORE_LAYOUT)
static_assert(sizeof(BindingValue)==20,"stock ARMv7 BindingValue");
static_assert(offsetof(BindingValue,m_value)==4,"stock ARMv7 payload");
static_assert(offsetof(BindingValue,m_stringValue)==12,"stock ARMv7 description");
static_assert(sizeof(CameraController)==136,"stock ARMv7 CameraController");
static_assert(offsetof(CameraController,m_camera)==84,"stock ARMv7 camera");
static_assert(offsetof(CameraController,m_followObject)==92,"stock ARMv7 follow object");
static_assert(offsetof(CameraController,m_followShape)==96,"stock ARMv7 follow shape");
#elif defined(__arm__)
static_assert(sizeof(BindingValue)==24,"native ARMv7 BindingValue");
static_assert(offsetof(BindingValue,m_value)==8,"native ARMv7 payload");
static_assert(offsetof(CameraController,m_camera)==88,"native ARMv7 camera");
static_assert(offsetof(CameraController,m_followObject)==96,"native ARMv7 follow object");
#elif defined(__aarch64__)
static_assert(sizeof(BindingValue)==40,"ARM64 BindingValue");
static_assert(offsetof(BindingValue,m_value)==8,"ARM64 payload");
static_assert(offsetof(CameraController,m_camera)==88,"ARM64 camera");
static_assert(offsetof(CameraController,m_followObject)==104,"ARM64 follow object");
#endif
