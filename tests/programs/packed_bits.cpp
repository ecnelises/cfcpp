#include <cstdio>
#include <vector>

// Exercise packed storage against a separate, uncompressed sequence. Keep
// the generator and the operation order fixed across compilers and targets.
struct Model {
  static constexpr unsigned limit = 193;
  std::vector<bool> bits;
  bool values[limit]{};
  unsigned size = 0;
  unsigned state = 0x4f12be91u;

  unsigned choose(unsigned count) {
    state = state * 1664525u + 1013904223u;
    return (state >> 8) % count;
  }

  bool step() {
    const unsigned pos = choose(size + 1);
    const bool bit = choose(2) != 0;
    const unsigned room = limit - size;
    switch (choose(13)) {
    case 0:
      if (room) {
        bits.push_back(bit);
        values[size++] = bit;
      }
      break;
    case 1:
      if (size) {
        bits.pop_back();
        --size;
      }
      break;
    case 2: {
      auto n = choose(limit + 1);
      bits.resize(n, bit);
      while (size < n)
        values[size++] = bit;
      size = n;
      break;
    }
    case 3: {
      auto n = choose(room + 1);
      auto it = bits.insert(bits.begin() + pos, n, bit);
      if (it != bits.begin() + pos)
        return false;
      for (unsigned i = size; i > pos; --i)
        values[i + n - 1] = values[i - 1];
      for (unsigned i = 0; i < n; ++i)
        values[pos + i] = bit;
      size += n;
      break;
    }
    case 4: {
      auto n = choose(size - pos + 1);
      auto it = bits.erase(bits.begin() + pos, bits.begin() + pos + n);
      if (it != bits.begin() + pos)
        return false;
      size -= n;
      for (unsigned i = pos; i < size; ++i)
        values[i] = values[i + n];
      break;
    }
    case 5:
      bits.flip();
      for (unsigned i = 0; i < size; ++i)
        values[i] = !values[i];
      break;
    case 6:
      if (pos < size) {
        bits[pos].flip();
        values[pos] = !values[pos];
      }
      break;
    case 7:
      if (pos < size) {
        auto other = choose(size);
        swap(bits[pos], bits[other]);
        bool old = values[pos];
        values[pos] = values[other];
        values[other] = old;
      }
      break;
    case 8:
      bits.reserve(choose(limit + 1));
      break;
    case 9:
      bits.shrink_to_fit();
      break;
    case 10: {
      size = choose(limit + 1);
      bits.assign(size, bit);
      for (unsigned i = 0; i < size; ++i)
        values[i] = bit;
      break;
    }
    case 11:
      if (pos < size) {
        auto other = choose(size);
        bits[pos] = bits[other];
        values[pos] = values[other];
      }
      break;
    case 12: {
      auto copy = bits;
      copy.flip();
      bits.swap(copy);
      bits.flip();
      if (bits != copy)
        return false;
      break;
    }
    }
    const auto &view = bits;
    if (view.size() != size || view.capacity() < size ||
        view.empty() != (size == 0))
      return false;
    for (unsigned i = 0; i < size; ++i)
      if (view[i] != values[i])
        return false;
    return true;
  }
};

int main() {
  Model model;
  for (int i = 0; i < 16384; ++i) {
    if (!model.step()) {
      std::printf("mismatch after step %d\n", i);
      return 1;
    }
  }
  std::printf("16384 transitions\n");
}
