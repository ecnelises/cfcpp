/* cf-test
purpose = "Retain the four deprecated POSIX error numbers as errc members."
clauses = ["system.error.syn","cerrno.syn"]
mode = "run"
result = 42
hosted = true
[cxx23]
clauses = ["depr.cerrno","system.error.syn"]
[cxx26]
clauses = ["depr.cerrno","system.error.syn"]
*/
#include <system_error>
#include <string>
#include <cerrno>
int main() {
  return int(std::errc::no_message_available) == ENODATA &&
                 int(std::errc::not_a_stream) == ENOSTR &&
                 int(std::errc::stream_timeout) == ETIME &&
                 int(std::errc::no_stream_resources) == ENOSR
             ? 42
             : 1;
}
