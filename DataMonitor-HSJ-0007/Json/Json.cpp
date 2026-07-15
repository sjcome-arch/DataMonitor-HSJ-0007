#include "Json.h"

#include <cctype>
#include <sstream>
#include <stdexcept>

namespace json {

namespace {

class Parser {
public:
    explicit Parser(const std::string& text) : text_(text) {}

    Value parseValue() {
        skipWhitespace();
        if (pos_ >= text_.size()) {
            throw std::runtime_error("json: unexpected end of input");
        }
        switch (text_[pos_]) {
            case '{': return parseObject();
            case '[': return parseArray();
            case '"': return Value(parseString());
            case 't':
            case 'f': return parseBool();
            case 'n': return parseNull();
            default: return parseNumber();
        }
    }

private:
    const std::string& text_;
    size_t pos_ = 0;

    void skipWhitespace() {
        while (pos_ < text_.size() && std::isspace(static_cast<unsigned char>(text_[pos_]))) {
            ++pos_;
        }
    }

    char peek() const { return pos_ < text_.size() ? text_[pos_] : '\0'; }

    void expect(char c) {
        if (peek() != c) {
            throw std::runtime_error(std::string("json: expected '") + c + "'");
        }
        ++pos_;
    }

    Value parseObject() {
        Value result = Value::object();
        expect('{');
        skipWhitespace();
        if (peek() == '}') {
            ++pos_;
            return result;
        }
        while (true) {
            skipWhitespace();
            std::string key = parseString();
            skipWhitespace();
            expect(':');
            Value value = parseValue();
            result.set(key, value);
            skipWhitespace();
            if (peek() == ',') {
                ++pos_;
                continue;
            }
            break;
        }
        skipWhitespace();
        expect('}');
        return result;
    }

    Value parseArray() {
        Value result = Value::array();
        expect('[');
        skipWhitespace();
        if (peek() == ']') {
            ++pos_;
            return result;
        }
        while (true) {
            Value value = parseValue();
            result.append(value);
            skipWhitespace();
            if (peek() == ',') {
                ++pos_;
                continue;
            }
            break;
        }
        skipWhitespace();
        expect(']');
        return result;
    }

    std::string parseString() {
        expect('"');
        std::string out;
        while (pos_ < text_.size() && text_[pos_] != '"') {
            char c = text_[pos_++];
            if (c == '\\' && pos_ < text_.size()) {
                char escaped = text_[pos_++];
                switch (escaped) {
                    case 'n': out += '\n'; break;
                    case 't': out += '\t'; break;
                    case 'r': out += '\r'; break;
                    case '"': out += '"'; break;
                    case '\\': out += '\\'; break;
                    case '/': out += '/'; break;
                    default: out += escaped; break;
                }
            } else {
                out += c;
            }
        }
        expect('"');
        return out;
    }

    Value parseNumber() {
        size_t start = pos_;
        if (peek() == '-') ++pos_;
        while (pos_ < text_.size() &&
               (std::isdigit(static_cast<unsigned char>(text_[pos_])) || text_[pos_] == '.' ||
                text_[pos_] == 'e' || text_[pos_] == 'E' || text_[pos_] == '+' || text_[pos_] == '-')) {
            ++pos_;
        }
        std::string number = text_.substr(start, pos_ - start);
        return Value(std::stod(number));
    }

    Value parseBool() {
        if (text_.compare(pos_, 4, "true") == 0) {
            pos_ += 4;
            return Value(true);
        }
        if (text_.compare(pos_, 5, "false") == 0) {
            pos_ += 5;
            return Value(false);
        }
        throw std::runtime_error("json: invalid literal");
    }

    Value parseNull() {
        if (text_.compare(pos_, 4, "null") == 0) {
            pos_ += 4;
            return Value();
        }
        throw std::runtime_error("json: invalid literal");
    }
};

std::string escape(const std::string& raw) {
    std::string out;
    for (char c : raw) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\t': out += "\\t"; break;
            case '\r': out += "\\r"; break;
            default: out += c; break;
        }
    }
    return out;
}

std::string indent(int level) { return std::string(static_cast<size_t>(level) * 2, ' '); }

}  // namespace

Value::Value() : type_(Type::Null) {}
Value::Value(bool value) : type_(Type::Boolean), boolValue_(value) {}
Value::Value(int value) : type_(Type::Number), numberValue_(value) {}
Value::Value(double value) : type_(Type::Number), numberValue_(value) {}
Value::Value(const char* value) : type_(Type::String), stringValue_(value) {}
Value::Value(std::string value) : type_(Type::String), stringValue_(std::move(value)) {}

Value Value::array() {
    Value v;
    v.type_ = Type::Array;
    return v;
}

Value Value::object() {
    Value v;
    v.type_ = Type::Object;
    return v;
}

Value Value::parse(const std::string& text) {
    Parser parser(text);
    return parser.parseValue();
}

Value::Type Value::type() const { return type_; }

void Value::append(Value value) { arrayValue_.push_back(std::move(value)); }

size_t Value::size() const { return arrayValue_.size(); }

const Value& Value::at(size_t index) const { return arrayValue_.at(index); }

void Value::set(const std::string& key, Value value) {
    for (auto& entry : objectValue_) {
        if (entry.first == key) {
            entry.second = std::move(value);
            return;
        }
    }
    objectValue_.emplace_back(key, std::move(value));
}

bool Value::has(const std::string& key) const {
    for (const auto& entry : objectValue_) {
        if (entry.first == key) return true;
    }
    return false;
}

const Value& Value::at(const std::string& key) const {
    for (const auto& entry : objectValue_) {
        if (entry.first == key) return entry.second;
    }
    throw std::out_of_range("json: key not found: " + key);
}

std::string Value::asString() const { return stringValue_; }
int Value::asInt() const { return static_cast<int>(numberValue_); }
double Value::asNumber() const { return numberValue_; }
bool Value::asBool() const { return boolValue_; }

std::string Value::dump(int indentLevel) const {
    std::ostringstream out;
    switch (type_) {
        case Type::Null:
            out << "null";
            break;
        case Type::Boolean:
            out << (boolValue_ ? "true" : "false");
            break;
        case Type::Number:
            out << numberValue_;
            break;
        case Type::String:
            out << '"' << escape(stringValue_) << '"';
            break;
        case Type::Array: {
            if (arrayValue_.empty()) {
                out << "[]";
                break;
            }
            out << "[\n";
            for (size_t i = 0; i < arrayValue_.size(); ++i) {
                out << indent(indentLevel + 1) << arrayValue_[i].dump(indentLevel + 1);
                if (i + 1 < arrayValue_.size()) out << ",";
                out << "\n";
            }
            out << indent(indentLevel) << "]";
            break;
        }
        case Type::Object: {
            if (objectValue_.empty()) {
                out << "{}";
                break;
            }
            out << "{\n";
            for (size_t i = 0; i < objectValue_.size(); ++i) {
                const auto& [key, value] = objectValue_[i];
                out << indent(indentLevel + 1) << '"' << escape(key) << "\": " << value.dump(indentLevel + 1);
                if (i + 1 < objectValue_.size()) out << ",";
                out << "\n";
            }
            out << indent(indentLevel) << "}";
            break;
        }
    }
    return out.str();
}

}  // namespace json
