// Each worker retains a separate initial image, dynamic initializer, reference,
// local guard and destructor chain. The caller owns the reports through join.
using thread_t = unsigned long;
extern "C" int pthread_create(thread_t *, const void *, void *(*)(void *),
                              void *);
extern "C" int pthread_join(thread_t, void **);

struct Report {
  int input, value, destroyed;
  int *main_slot;
};
thread_local Report *report;
thread_local int starts;
thread_local int number = 7;
thread_local int &alias = number;
int seed() {
  ++starts;
  return alias + 4;
}
thread_local int initial = seed();

struct Marker {
  int digit;
  ~Marker() {
    if (report)
      report->destroyed = report->destroyed * 10 + digit;
  }
};
thread_local Marker outer{1};
int step(int n) {
  thread_local Marker pair[2]{{2}, {3}};
  thread_local int local = n + initial;
  return local++;
}
void *worker(void *arg) {
  auto r = static_cast<Report *>(arg);
  report = r;
  if (initial != 11 || starts != 1 || outer.digit != 1 || &alias != &number ||
      &alias == r->main_slot)
    return arg;
  alias = r->input;
  int value = step(number);
  if (value != 11 + r->input || step(0) != value + 1 || starts != 1)
    return arg;
  r->value = value;
  return nullptr;
}
int main() {
  if (step(2) != 13 || initial != 11)
    return 1;
  number = 40;
  for (int pass = 0; pass < 4; ++pass) {
    Report outputs[4]{};
    thread_t threads[4];
    for (int i = 0; i < 4; ++i) {
      outputs[i].input = pass * 10 + i;
      outputs[i].main_slot = &number;
      if (pthread_create(&threads[i], nullptr, worker, &outputs[i]))
        return 2;
    }
    for (int i = 0; i < 4; ++i) {
      void *result;
      if (pthread_join(threads[i], &result) || result)
        return 3;
      if (outputs[i].value != outputs[i].input + 11)
        return 4;
      if (outputs[i].destroyed != 321)
        return 5;
    }
  }
  return starts == 1 && alias == 40 && step(0) == 14 ? 0 : 6;
}
