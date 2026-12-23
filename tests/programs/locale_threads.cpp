// Replacing the global facet table and taking the default snapshot must
// transfer ownership before another writer can retire the previous table.
#include <atomic>
#include <locale>
#if __has_include(<pthread.h>)
#include <pthread.h>
using Thread = pthread_t;
#else
using Thread = unsigned long;
extern "C" int pthread_create(Thread *, const void *, void *(*)(void *),
                              void *);
extern "C" int pthread_join(Thread, void **);
#endif
constexpr int workers = 6;
constexpr int rounds = 320;
std::atomic<int> live{0};
std::atomic<int> errors{0};
std::atomic<int> ready{0};
struct Tag : std::locale::facet {
  inline static std::locale::id id;
  int value;
  explicit Tag(int n) : value(n) { live.fetch_add(1); }
  ~Tag() override { live.fetch_sub(1); }
};
void check_snapshot(const std::locale &loc) {
  if (!std::has_facet<Tag>(loc)) {
    errors.fetch_add(1);
    return;
  }
  int n = std::use_facet<Tag>(loc).value;
  if (n < 0 || n >= rounds)
    errors.fetch_add(1);
}
void *switch_table(void *) {
  ready.fetch_add(1);
  while (ready.load() < workers) {
  }
  for (int i = 0; i < rounds; ++i) {
    std::locale next(std::locale::classic(), new Tag(i));
    std::locale before = std::locale::global(next);
    std::locale current;
    check_snapshot(before);
    check_snapshot(current);
    if (std::use_facet<Tag>(next).value != i)
      errors.fetch_add(1);
  }
  return nullptr;
}
int main() {
  std::locale initial;
  std::locale::global(std::locale(initial, new Tag(0)));
  Thread group[workers];
  for (int i = 0; i < workers; ++i)
    if (pthread_create(&group[i], nullptr, switch_table, nullptr))
      return 1;
  for (auto &id : group)
    if (pthread_join(id, nullptr))
      return 2;
  std::locale::global(initial);
  if (errors.load() != 0 || std::locale() != initial)
    return 3;
  return live.load() == 0 ? 0 : 4;
}
