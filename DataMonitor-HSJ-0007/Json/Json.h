#pragma once

#include <string>
#include <utility>
#include <vector>

namespace json {

// Minimal JSON value model. Supports enough of the JSON grammar (object, array,
// string, number, bool, null) to persist a flat list of domain records to a
// human-readable file without pulling in an external dependency.
class Value {
public:
    enum class Type { Null, Boolean, Number, String, Array, Object };

    Value();
    Value(bool value);
    Value(int value);
    Value(double value);
    Value(const char* value);
    Value(std::string value);

    static Value array();
    static Value object();
    static Value parse(const std::string& text);

    Type type() const;

    void append(Value value);
    size_t size() const;
    const Value& at(size_t index) const;

    void set(const std::string& key, Value value);
    bool has(const std::string& key) const;
    const Value& at(const std::string& key) const;

    std::string asString() const;
    int asInt() const;
    double asNumber() const;
    bool asBool() const;

    std::string dump(int indentLevel = 0) const;

private:
    Type type_ = Type::Null;
    bool boolValue_ = false;
    double numberValue_ = 0.0;
    std::string stringValue_;
    std::vector<Value> arrayValue_;
    std::vector<std::pair<std::string, Value>> objectValue_;
};

}  // namespace json
