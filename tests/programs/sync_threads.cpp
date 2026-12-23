// Native Linux test of [syncstream.syncbuf.members]. The sink uses
// disjoint slots even on overlap so a broken lock can be diagnosed.
#include <atomic>
#include <syncstream>

#if __has_include(<pthread.h>)
#include <pthread.h>
using Thread = pthread_t;
#else
using Thread = unsigned long;
extern "C" int pthread_create(Thread *, const void *, void *(*)(void *),
                              void *);
extern "C" int pthread_join(Thread, void **);
#endif

constexpr int workers = 8, rounds = 512, width = 48;
constexpr int total = workers * rounds * width;
struct Sink : std::streambuf {
  std::atomic<int> cursor{0}, active{0}, errors{0}, flushes{0};
  char bytes[total]{};

  std::streamsize xsputn(const char *s, std::streamsize n) override {
    if (active.fetch_add(1))
      errors.fetch_add(1);
    int first = cursor.fetch_add(static_cast<int>(n));
    if (first < 0 || first + n > total)
      errors.fetch_add(1);
    else
      for (int i = 0; i < n; ++i)
        bytes[first + i] = s[i];
    active.fetch_sub(1);
    return n;
  }
  int sync() override {
    if (active.fetch_add(1))
      errors.fetch_add(1);
    flushes.fetch_add(1);
    active.fetch_sub(1);
    return 0;
  }
};

Sink sink;
std::atomic<int> ready{0};

void *write_frames(void *p) {
  auto tag = *static_cast<char *>(p);
  std::osyncstream out(&sink);
  ready.fetch_add(1);
  while (ready.load() < workers) {
  }
  for (int i = 0; i < rounds; ++i) {
    out.put('[');
    for (int k = 2; k < width; ++k)
      out.put(tag);
    out.put(']');
    out << std::flush_emit;
  }
  return nullptr;
}

int main() {
  Thread group[workers];
  char tags[workers];
  for (int i = 0; i < workers; ++i) {
    tags[i] = static_cast<char>('a' + i);
    if (pthread_create(&group[i], nullptr, write_frames, &tags[i]))
      return 1;
  }
  for (int i = 0; i < workers; ++i)
    if (pthread_join(group[i], nullptr))
      return 2;
  if (sink.errors.load() || sink.cursor.load() != total ||
      sink.flushes.load() != workers * rounds)
    return 3;
  int seen[workers]{};
  for (int i = 0; i < total; i += width) {
    if (sink.bytes[i] != '[' || sink.bytes[i + width - 1] != ']')
      return 4;
    char tag = sink.bytes[i + 1];
    if (tag < 'a' || tag >= 'a' + workers)
      return 5;
    ++seen[tag - 'a'];
    for (int k = 2; k < width - 1; ++k)
      if (sink.bytes[i + k] != tag)
        return 6;
  }
  for (int count : seen)
    if (count != rounds)
      return 7;
  return 0;
}
