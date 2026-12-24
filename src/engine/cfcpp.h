#ifndef CFCPP_ENGINE_H
#define CFCPP_ENGINE_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

// The public C types share the cf_ prefix with the exported functions.
// NOLINTBEGIN(readability-identifier-naming)
typedef struct cf_engine cf_engine;
typedef struct cf_result cf_result;
enum cf_status {
  CF_OK = 0,
  CF_INVALID_ARGUMENT = 1,
  CF_BUSY = 2,
  CF_IDLE = 3,
  CF_OUT_OF_MEMORY = 4,
  CF_INTERNAL_ERROR = 5
};
// NOLINTEND(readability-identifier-naming)

// Upper 16 bits = major version. No configuration keys in 1.0.
uint32_t cf_abi_version(void);
int cf_engine_create(const uint8_t *config, size_t size, cf_engine **out);
// One synchronous submission per engine. The input is borrowed for this
// call only. CF_OK includes failed jobs, diagnostics and guest traps.
int cf_submit(cf_engine *engine, const uint8_t *request, size_t size,
              cf_result **out);
// Safe from a second thread. Best effort until the final cancellation poll.
int cf_cancel(cf_engine *engine);
// Borrowed bytes, no trailing NUL required. Results may outlive the engine.
const uint8_t *cf_result_bytes(const cf_result *result, size_t *size);
void cf_result_release(cf_result *result);
void cf_engine_release(cf_engine *engine);

#ifdef __cplusplus
}
#endif
#endif
