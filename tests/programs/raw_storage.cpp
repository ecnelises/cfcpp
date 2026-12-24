#include <cstdio>
#include <memory>

// Try each possible failure position, including the first and last
// element. After each failure the same allocation must be reusable.
constexpr int width = 128;
int attempted;
int completed;
int fail;
int released;
bool live[width];
bool error;

struct Probe {
  int id;
  int source;

  explicit Probe(int value = 0) : id(attempted++), source(value) {
    if (id == fail)
      throw id;
    if (id < 0 || id >= width || live[id])
      error = true;
    else
      live[id] = true;
    ++completed;
  }

  ~Probe() {
    if (id < 0 || id >= width || !live[id])
      error = true;
    else
      live[id] = false;
    ++released;
  }
};

int main() {
  namespace r = std::ranges;
  std::allocator<Probe> storage;
  auto out = storage.allocate(width);
  auto end = out + width;
  int data[width];
  for (int i = 0; i < width; ++i)
    data[i] = 2 * i + 1;
  int trials = 0;
  for (int op = 0; op < 10; ++op) {
    for (fail = 0; fail <= width; ++fail) {
      attempted = completed = released = 0;
      try {
        switch (op) {
        case 0:
          std::uninitialized_default_construct_n(out, width);
          break;
        case 1:
          r::uninitialized_default_construct(out, end);
          break;
        case 2:
          std::uninitialized_value_construct(out, end);
          break;
        case 3:
          r::uninitialized_value_construct_n(out, width);
          break;
        case 4:
          std::uninitialized_fill(out, end, 17);
          break;
        case 5:
          r::uninitialized_fill_n(out, width, 17);
          break;
        case 6:
          std::uninitialized_copy_n(data, width, out);
          break;
        case 7:
          r::uninitialized_copy(data, data + width, out, end);
          break;
        case 8:
          std::uninitialized_move(data, data + width, out);
          break;
        case 9:
          r::uninitialized_move_n(data, width, out, end);
          break;
        }
        if (fail != width || released != 0)
          return 1;
        for (int i = 0; i < width; ++i) {
          int expected = op < 4 ? 0 : op < 6 ? 17 : data[i];
          if (out[i].id != i || out[i].source != expected)
            return 2;
        }
        r::destroy(out, end);
      } catch (int n) {
        if (n != fail || attempted != n + 1)
          return 3;
      }
      if (error || completed != fail || released != completed)
        return 4;
      for (auto alive : live)
        if (alive)
          return 5;
      ++trials;
    }
  }
  storage.deallocate(out, width);
  std::printf("%d construction trials\n", trials);
}
