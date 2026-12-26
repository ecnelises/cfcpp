#include "engine/cfcpp.h"
#undef NDEBUG
#include <assert.h>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#include <process.h>
#include <windows.h>
#else
#include <pthread.h>
#include <sched.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char infinite[] =
    "{\"schema\":\"cfcpp.request/1\",\"operation\":\"run\","
    "\"limits\":{\"vm_steps\":100000000},"
    "\"project\":{\"roots\":[\"a\"],\"files\":[{\"path\":\"a\","
    "\"utf8\":\"int main(){for(;;){}}\"}]}}";
static void *submit_loop(void *engine) {
  cf_result *result = NULL;
  assert(cf_submit(engine, (const uint8_t *)infinite, strlen(infinite),
                   &result) == CF_OK);
  return result;
}

#ifdef _WIN32
struct submission {
  cf_engine *engine;
  cf_result *owned;
};

static unsigned __stdcall submit_thread(void *arg) {
  struct submission *job = arg;
  job->owned = submit_loop(job->engine);
  return 0;
}
#endif

static void test_cancel(cf_engine *engine) {
#ifdef _WIN32
  struct submission job = {engine, NULL};
  HANDLE worker = (HANDLE)_beginthreadex(NULL, 0, submit_thread, &job, 0, NULL);
  assert(worker);
  while (cf_cancel(engine) == CF_IDLE)
    SwitchToThread();
  assert(WaitForSingleObject(worker, INFINITE) == WAIT_OBJECT_0);
  CloseHandle(worker);
  cf_result *owned = job.owned;
#else
  pthread_t worker;
  assert(pthread_create(&worker, NULL, submit_loop, engine) == 0);
  while (cf_cancel(engine) == CF_IDLE)
    sched_yield();
  void *owned;
  assert(pthread_join(worker, &owned) == 0);
#endif
  size_t n;
  const uint8_t *bytes = cf_result_bytes(owned, &n);
  char *copy = malloc(n + 1);
  memcpy(copy, bytes, n);
  copy[n] = 0;
  assert(strstr(copy, "\"job\":\"cancelled\""));
  free(copy);
  cf_result_release(owned);
  assert(cf_cancel(engine) == CF_IDLE);
}

int main(int argc, char **argv) {
#ifdef _WIN32
  _setmode(_fileno(stdin), _O_BINARY);
  _setmode(_fileno(stdout), _O_BINARY);
#endif
  cf_engine *engine = NULL;
  cf_result *result = NULL;
  size_t size = 1;
  assert(cf_abi_version() == 0x10000);
  assert(cf_engine_create(NULL, 1, &engine) == CF_INVALID_ARGUMENT && !engine);
  assert(cf_engine_create((const uint8_t *)"{\"x\":0}", 7, &engine) ==
         CF_INVALID_ARGUMENT);
  assert(cf_engine_create(NULL, 0, &engine) == CF_OK);
  assert(cf_submit(engine, NULL, 0, &result) == CF_INVALID_ARGUMENT && !result);
  assert(!cf_result_bytes(NULL, &size) && !size);
  if (argc == 2 && !strcmp(argv[1], "--cancel"))
    test_cancel(engine);
  static uint8_t input[9 << 20];
  size = fread(input, 1, sizeof(input), stdin);
  assert(cf_submit(engine, input, size, &result) == CF_OK);
  memset(input, 0, size);
  cf_engine_release(engine);
  const uint8_t *bytes = cf_result_bytes(result, &size);
  assert(bytes && size);
  assert(fwrite(bytes, 1, size, stdout) == size);
  cf_result_release(result);
  cf_result_release(NULL);
  cf_engine_release(NULL);
}
