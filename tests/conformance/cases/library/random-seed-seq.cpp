/* cf-test
purpose = "Exercise coincident writes and each seed mixing threshold."
clauses = ["rand.util.seedseq", "rand.req.seedseq"]
mode = "run"
result = 42
hosted = true
*/
#include <random>
unsigned digest(std::seed_seq &seq, int n) {
  unsigned long long words[624];
  seq.generate(words, words + n);
  unsigned sum = 0;
  for (int i = 0; i < n; ++i) {
    if (words[i] > 0xffffffffull)
      return 0;
    sum = sum * 37u + words[i];
  }
  return sum;
}
int main() {
  std::seed_seq seq{1, 2, 3, 4};
  unsigned data[4];
  seq.param(data);
  seq.generate(data, data);
  if (seq.size() != 4 || data[0] != 1 || data[3] != 4)
    return 2;
  if (digest(seq, 1) != 4146227409u)
    return 1;
  if (digest(seq, 2) != 129655201u)
    return 1;
  if (digest(seq, 3) != 2917738909u)
    return 1;
  if (digest(seq, 4) != 895097160u)
    return 1;
  if (digest(seq, 5) != 208371728u)
    return 1;
  if (digest(seq, 6) != 2658518374u)
    return 1;
  if (digest(seq, 7) != 4271126685u)
    return 1;
  if (digest(seq, 38) != 496357797u)
    return 1;
  if (digest(seq, 39) != 4023787011u)
    return 1;
  if (digest(seq, 67) != 2182898076u)
    return 1;
  if (digest(seq, 68) != 4103256920u)
    return 1;
  return 42;
}
