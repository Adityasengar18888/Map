#pragma once

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <iostream>

namespace Json {

    // Forward declarations
    class Value;

    // --- Enum for JSON value types ---
    enum ValueType {
        nullValue,
        intValue,
        uintValue,
        realValue,
        stringValue,
        booleanValue,
        arrayValue,
        objectValue
    };

    // --- Main JSON Value Class ---
    class Value {
    public:
        // Constructors
        Value(ValueType type = nullValue);
        Value(int value);
        Value(const char* value);
        Value(const std::string& value);
        Value(double value);
        Value(bool value);

        // Public methods to check type
        bool isNull() const;
        bool isBool() const;
        bool isInt() const;
        bool isString() const;
        bool isArray() const;
        bool isObject() const;

        // Public methods to get value (with default)
        std::string asString() const;
        int asInt() const;
        double asDouble() const;
        bool asBool() const;

        // Array and Object access
        size_t size() const;
        Value& operator[](const std::string& key);
        const Value& operator[](const std::string& key) const;
        Value& operator[](size_t index);
        const Value& operator[](size_t index) const;

        void append(const Value& value);

    private:
        // private members
        ValueType type_;
        std::map<std::string, Value> objectValues_;
        std::vector<Value> arrayValues_;
        std::string stringValue_;
        
    };

    // --- JSON Reader/Parser Class ---
    class Reader {
    public:
        Reader() = default;
        bool parse(const std::string& document, Value& root);
    };

    // --- JSON Writer Class ---
    class StreamWriter {
    public:
        StreamWriter() = default;
        virtual void write(const Value& root, std::ostream* os) = 0;
        virtual ~StreamWriter() = default;
    };
    
    class StreamWriterBuilder {
    public:
        StreamWriterBuilder();
        std::unique_ptr<StreamWriter> newStreamWriter() const;
    };

}