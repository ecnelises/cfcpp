#include <utility>

// The parameter contributes the same bytes in each name. Function
// identifiers of length 7, 8 and 9 give decorations of 4095, 4096 and
// 4097 bytes. The first stays literal and the last two must be distinct.
using Sequence = std::make_integer_sequence<int, 722>;

#ifdef PROVIDER
Sequence sequence_value;
Sequence *sequence_pointer = &sequence_value;
int literal(Sequence *) { return 10; }
int boundary(Sequence *) { return 12; }
int shortened(Sequence *) { return 20; }
#else
extern Sequence sequence_value;
extern Sequence *sequence_pointer;
int literal(Sequence *);
int boundary(Sequence *);
int shortened(Sequence *);
int main() {
  if (sequence_pointer != &sequence_value)
    return 1;
  return literal(nullptr) + boundary(sequence_pointer) + shortened(nullptr);
}
#endif
