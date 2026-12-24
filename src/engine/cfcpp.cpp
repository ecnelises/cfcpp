#include "engine/cfcpp.h"
#include "engine/protocol.hpp"
#include <atomic>
#include <memory>

struct cf_engine {
  enum State { Idle, Running, Cancelling };
  std::atomic<State> state{Idle};
  cf::Engine instance;
};
struct cf_result {
  cf::string bytes;
};

extern "C" {
uint32_t cf_abi_version(void) { return 1u << 16; }

int cf_engine_create(const uint8_t *config, size_t size, cf_engine **out) {
  if (!out)
    return CF_INVALID_ARGUMENT;
  *out = nullptr;
  if (size && (!config || size > 4096))
    return CF_INVALID_ARGUMENT;
  try {
    if (size && !cf::Json::parse({reinterpret_cast<const char *>(config), size})
                     .object()
                     .empty())
      return CF_INVALID_ARGUMENT;
    *out = new cf_engine;
    return CF_OK;
  } catch (const std::bad_alloc &) {
    return CF_OUT_OF_MEMORY;
  } catch (const std::runtime_error &) {
    return CF_INVALID_ARGUMENT;
  } catch (...) {
    return CF_INTERNAL_ERROR;
  }
}

int cf_submit(cf_engine *engine, const uint8_t *request, size_t size,
              cf_result **out) {
  if (!out)
    return CF_INVALID_ARGUMENT;
  *out = nullptr;
  if (!engine || !request)
    return CF_INVALID_ARGUMENT;
  auto expected = cf_engine::Idle;
  if (!engine->state.compare_exchange_strong(expected, cf_engine::Running))
    return CF_BUSY;
  struct Reset {
    cf_engine &engine;
    ~Reset() { engine.state.store(cf_engine::Idle); }
  } reset{*engine};
  try {
    cf::CancelCheck check = [engine](cf::string_view) {
      return engine->state.load() == cf_engine::Cancelling;
    };
    auto result = std::make_unique<cf_result>();
    result->bytes = cf::wire::submit(
        engine->instance, {reinterpret_cast<const char *>(request), size},
        &check);
    *out = result.release();
    return CF_OK;
  } catch (const std::bad_alloc &) {
    return CF_OUT_OF_MEMORY;
  } catch (...) {
    return CF_INTERNAL_ERROR;
  }
}

int cf_cancel(cf_engine *engine) {
  if (!engine)
    return CF_INVALID_ARGUMENT;
  auto expected = cf_engine::Running;
  engine->state.compare_exchange_strong(expected, cf_engine::Cancelling);
  return expected == cf_engine::Idle ? CF_IDLE : CF_OK;
}
const uint8_t *cf_result_bytes(const cf_result *result, size_t *size) {
  if (!size)
    return nullptr;
  *size = result ? result->bytes.size() : 0;
  return result ? reinterpret_cast<const uint8_t *>(result->bytes.data())
                : nullptr;
}
void cf_engine_release(cf_engine *engine) { delete engine; }
void cf_result_release(cf_result *result) { delete result; }
}
