int pick(long) { return 1; }
int pick(int, int) { return 2; }
int pick(int *) { return 3; }
template <class T>
  requires(sizeof(T) > 8)
int pick(T) {
  return 4;
}
template <class T> int pick(T *) { return 5; }
int pick(int) { return 42; }
int main() { return pick(7); }
