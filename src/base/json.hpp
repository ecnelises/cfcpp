#pragma once
#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace cf {
// JSON numbers in the interchange formats are integers. Floating literals are
// transported as their exact bit pattern, including signed zero and NaN payloads.
struct Json {
    using Array = std::vector<Json>;
    using Object = std::map<std::string, Json, std::less<>>;
    std::variant<std::nullptr_t, bool, int64_t, std::string, Array, Object> data;

    Json() : data(nullptr) {}
    Json(bool b) : data(b) {}
    Json(int n) : data(int64_t(n)) {}
    Json(unsigned n) : data(int64_t(n)) {}
    Json(int64_t n) : data(n) {}
    Json(std::string s) : data(std::move(s)) {}
    Json(std::string_view s) : data(std::string(s)) {}
    Json(const char* s) : data(std::string(s)) {}
    Json(Array a) : data(std::move(a)) {}
    Json(Object o) : data(std::move(o)) {}
    Json(std::initializer_list<Object::value_type> o) : data(Object(o)) {}

    const Json& at(std::string_view key) const;
    const Json& get(std::string_view key) const;
    Json& operator[](std::string key);
    const Array& array() const;
    const Object& object() const;
    const std::string& str() const;
    int64_t number() const;
    int integer() const;
    bool boolean() const;
    bool null() const { return data.index() == 0; }
    std::string dump(bool pretty = false) const;
    static Json parse(std::string_view input);
};
std::string quote(std::string_view s);
std::string utf8(uint32_t cp);
} // namespace cf
