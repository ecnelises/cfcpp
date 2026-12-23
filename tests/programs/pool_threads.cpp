#include <atomic>
#include <memory_resource>

#ifdef __CFCPP__
using ThreadId = unsigned long;
extern "C" int pthread_create(ThreadId *, const void *, void *(*)(void *),
                              void *);
extern "C" int pthread_join(ThreadId, void **);
#else
#include <pthread.h>
using ThreadId = pthread_t;
#endif

struct Work {
  std::pmr::synchronized_pool_resource *pool;
  std::atomic<int> *ready;
  int id;
  int errors;
};

void *worker(void *raw) {
  auto &job = *static_cast<Work *>(raw);
  auto *fallback = std::pmr::new_delete_resource();
  job.ready->fetch_add(1);
  while (job.ready->load() != 8) {
  }
  for (int i = 0; i < 512; ++i) {
    auto r =
        std::pmr::set_default_resource((i + job.id) % 2 ? nullptr : job.pool);
    if (r != job.pool && r != fallback)
      ++job.errors;
    auto current = std::pmr::get_default_resource();
    if (current != job.pool && current != fallback)
      ++job.errors;
    int *blocks[8];
    for (int j = 0; j < 8; ++j) {
      auto p = job.pool->allocate(sizeof(int) * (j + 1), alignof(int));
      blocks[j] = static_cast<int *>(p);
      blocks[j][j] = (job.id * 512 + i) * 8 + j;
    }
    for (int j = 7; j >= 0; --j) {
      if (blocks[j][j] != (job.id * 512 + i) * 8 + j)
        ++job.errors;
      job.pool->deallocate(blocks[j], sizeof(int) * (j + 1), alignof(int));
    }
  }
  return nullptr;
}

int main() {
  std::pmr::synchronized_pool_resource pool;
  std::atomic<int> ready{0};
  auto old = std::pmr::set_default_resource(&pool);
  Work jobs[8]{};
  ThreadId threads[8];
  for (int i = 0; i < 8; ++i) {
    jobs[i] = Work{&pool, &ready, i, 0};
    if (pthread_create(&threads[i], nullptr, worker, &jobs[i]))
      return 1;
  }
  int errors = 0;
  for (int i = 0; i < 8; ++i) {
    if (pthread_join(threads[i], nullptr))
      return 2;
    errors += jobs[i].errors;
  }
  std::pmr::set_default_resource(old);
  pool.release();
  return errors ? 3 : 0;
}
