/* cf-test
purpose = "A pointer returned by a thread cannot access the thread object after join."
clauses = ["basic.stc.thread", "basic.life"]
mode = "vm-ub"
code = "E.vm.ub.lifetime"
*/
extern "C" int pthread_create(unsigned long *, const void *, void *(*)(void *),
                              void *);
extern "C" int pthread_join(unsigned long, void **);
thread_local int n = 42;
void *worker(void *) { return &n; }
int main() {
  unsigned long t;
  void *p;
  if (pthread_create(&t, nullptr, worker, nullptr) || pthread_join(t, &p))
    return 1;
  return *static_cast<int *>(p); // cf-fail
}
