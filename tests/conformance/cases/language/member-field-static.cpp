/* cf-test
purpose = "Zero-initialization supplies null member pointers for static and thread storage, including array elements."
clauses = ["basic.start.static", "dcl.init", "conv.mem"]
mode = "run"
result = 42
*/
struct S { int first; };
using P = int S::*;
P a;
P b[3];
thread_local P thread;
int main() {
  static P local;
  if (a || b[0] || b[2] || local || thread)
    return 1;
  a = &S::first;
  S object{42};
  return a && !thread ? object.*a : 2;
}
