/* cf-test
purpose = "Use a polymorphic allocator and emit on flush with a nondefault allocator type."
clauses = ["syncstream.syncbuf.cons","ostream.manip"]
mode = "run"
result = 42
hosted = true
*/
#include <syncstream>
#include <sstream>
#include <utility>
#include <memory_resource>
int main() {
  char a[1024];
  std::pmr::monotonic_buffer_resource arena(a, sizeof(a));
  using A = std::pmr::polymorphic_allocator<char>;
  using Buf = std::basic_syncbuf<char, std::char_traits<char>, A>;
  std::stringbuf b;
  Buf sb(&b, A(&arena));
  std::ostream out(&sb);
  out << std::emit_on_flush << "long enough for custom storage " << 42
      << std::flush;
  return sb.get_allocator().resource() == &arena &&
                 b.str() == "long enough for custom storage 42"
             ? 42
             : 1;
}
