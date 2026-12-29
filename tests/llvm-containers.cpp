// Exercise growth beyond the inline capacity, movement of overlapping
// ranges, StringMap rehashing and insertion after erasure.
#include "llvm/ADT/SmallVector.h"
#include "llvm/ADT/StringMap.h"
#include <cstdio>

int main() {
  llvm::SmallVector<unsigned, 4> data;
  for (unsigned i = 0; i < 513; ++i) {
    data.push_back(i ^ 42);
    data.append(i % 5, data.back());
    if (i % 7 == 0 && data.size() > 12)
      data.erase(data.begin() + 3, data.begin() + 8);
    std::printf("%u %u %u %u\n", i, unsigned(data.size()),
                data[i % data.size()], data.back());
  }

  llvm::StringMap<int> table;
  for (int i = 0; i < 2048; ++i) {
    char key[20];
    std::snprintf(key, sizeof(key), "name%d", i % 479);
    table[key] += i;
    int n = table.lookup(key);
    if (i % 7 == 2)
      table.erase(key);
    std::printf("%d %d %u\n", i, n, unsigned(table.size()));
  }
}
