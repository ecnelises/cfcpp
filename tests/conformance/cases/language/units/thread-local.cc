int calls;
int seed() {
  ++calls;
  return 17;
}
thread_local int n = seed();
inline int *other() {
  thread_local int k = 25;
  return &k;
}
int *get() { return &n; }
int *peer() { return other(); }
