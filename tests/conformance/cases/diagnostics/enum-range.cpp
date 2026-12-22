/* cf-test
purpose = "An implicit successor must fit the explicitly specified underlying type."
clauses = ["dcl.enum"]
mode = "diagnose"
code = "E.enum.range"
*/
enum class Index : unsigned char {
    end = 255,
    overflow // cf-fail
};
