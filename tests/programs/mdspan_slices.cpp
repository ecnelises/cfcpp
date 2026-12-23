#include <cstdio>
#include <mdspan>

using Shape = std::dims<3, int>;
using std::full_extent;

unsigned state = 5050;
int draw(int n) {
  state = 1664525 * state + 1013904223;
  return int((state >> 8) % unsigned(n));
}

struct Interval {
  int first, last, step;
  int count() const { return (last - first + step - 1) / step; }
};

Interval interval(int size) {
  int first = draw(size + 1);
  return {first, first + draw(size - first + 1), 1 + draw(4)};
}

// The oracle uses independent physical pitches for each source layout.
// Check every selected address, including a second slice through a plane.
template <class M>
bool check(M map, int x, int y, int z, int sx, int sy, int sz) {
  int data[512]{};
  std::mdspan v(data, map);
  int required = (x - 1) * sx + (y - 1) * sy + (z - 1) * sz + 1;
  if (map.required_span_size() != required)
    return false;
  auto a = interval(x), b = interval(y), c = interval(z);
  auto sub = std::submdspan(v, std::range_slice{a.first, a.last, a.step},
                            std::extent_slice{b.first, b.count(), b.step},
                            std::range_slice{c.first, c.last, c.step});
  int offset = a.first == x || b.first == y || c.first == z
                   ? required
                   : a.first * sx + b.first * sy + c.first * sz;
  if (sub.data_handle() != data + offset || sub.extent(0) != a.count() ||
      sub.extent(1) != b.count() || sub.extent(2) != c.count())
    return false;
  if (sub.stride(0) != sx * (a.count() > 1 ? a.step : 1) ||
      sub.stride(1) != sy * (b.count() > 1 ? b.step : 1) ||
      sub.stride(2) != sz * (c.count() > 1 ? c.step : 1))
    return false;
  int changes = 0;
  for (int i = a.first; i < a.last; i += a.step)
    for (int j = b.first; j < b.last; j += b.step)
      for (int k = c.first; k < c.last; k += c.step) {
        int pos = i * sx + j * sy + k * sz;
        int &ref = sub[(i - a.first) / a.step, (j - b.first) / b.step,
                       (k - c.first) / c.step];
        if (&ref != data + pos || ref != 0)
          return false;
        ref = ++changes;
      }
  if (changes != int(sub.size()))
    return false;
  int mid = draw(y);
  auto plane = std::submdspan(v, full_extent, mid, full_extent);
  auto row = std::submdspan(plane, std::pair{a.first, a.last},
                            std::pair{c.first, c.last});
  for (int i = a.first; i < a.last; ++i)
    for (int k = c.first; k < c.last; ++k)
      if (&row[i - a.first, k - c.first] != data + i * sx + mid * sy + k * sz)
        return false;
  return true;
}

int main() {
  for (int t = 0; t < 1024; ++t) {
    int x = 1 + draw(7), y = 1 + draw(7), z = 1 + draw(7);
    Shape e(x, y, z);
    int left = (x + 3) / 4 * 4, right = (z + 3) / 4 * 4;
    if (!check(std::layout_left::mapping<Shape>(e), x, y, z, 1, x, x * y) ||
        !check(std::layout_right::mapping<Shape>(e), x, y, z, y * z, z, 1) ||
        !check(std::layout_left_padded<4>::mapping<Shape>(e), x, y, z, 1, left,
               left * y) ||
        !check(std::layout_right_padded<4>::mapping<Shape>(e), x, y, z,
               right * y, right, 1) ||
        !check(
            std::layout_stride::mapping<Shape>(e, std::array<int, 3>{8, 1, 64}),
            x, y, z, 8, 1, 64)) {
      std::printf("Failed at %d with dimensions %d x %d x %d\n", t, x, y, z);
      return 1;
    }
  }
  std::puts("5120 multidimensional selections");
}
