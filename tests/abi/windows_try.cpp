// Each side sees only the declarations of the other. Both object files
// use cfcpp's exception runtime, including when targeting Microsoft x64.
struct Part {
  int digit;
  ~Part() noexcept(false);
};
struct Owner {
  Part first, second;
  explicit Owner(int n);
  ~Owner() noexcept(false);
};
extern int trace;
void note(int n);

#ifdef PROVIDER
int make(int n) {
  if (n == 3)
    throw 4;
  return n;
}
Owner::Owner(int n) try : first{1}, second{make(n)} {
} catch (int value) {
  note(value + n);
}
Owner::~Owner() noexcept(false) try {
  note(5);
} catch (int value) {
  note(6);
  throw value + 1;
}
#else
int trace;
void note(int n) { trace = trace * 10 + n; }
Part::~Part() noexcept(false) {
  note(digit);
  if (digit == 2)
    throw 41;
}
int main() {
  try {
    Owner failed(3);
    return 1;
  } catch (int n) {
    if (n != 4 || trace != 17)
      return 2;
  }
  trace = 0;
  try {
    Owner object(2);
  } catch (int n) {
    return trace == 5216 ? n : 3;
  }
  return 4;
}
#endif
