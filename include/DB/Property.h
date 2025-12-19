#pragma once

#include <functional>
#include <mutex>
#include <string>

namespace DB {

// DataBinding Property: A data container that notify when it changes.
template<typename T>
class Property {

public:
    void set(const T& v) {
        std::lock_guard<std::mutex> lock(_mutex);
        if (_value != v) {
            _value = v;
            if (_onChange) _onChange(_value);
        }
    }
    
    T get() {
        std::lock_guard<std::mutex> lock(_mutex);
        return _value;
    }

    /*---------------------------------------------------
        Bindings to functions, called onChange
    ---------------------------------------------------*/
    // Binds a function to the property changes. 
    // In other words, when the property data changes, the function is called.
    void bind(std::function<void(const T&)> onChange) {
        _onChange = onChange;
    }

    // Binds to another property of the same type.
    void bind(Property<T>& target) {
        _onChange = [&target](const T& v) { target.set(v); };
    }

    // Binds to another property with type conversion.
    template<typename U, typename Converter>
    void bind(Property<U>& target, Converter converter) {
        _onChange = [&target, converter](const T& v) { target.set(converter(v)); };
    }

    // Binds to a member function of an object (const reference parameter).
    template<typename Obj>
    void bind(Obj* obj, void (Obj::*method)(const T&)) {
        _onChange = [obj, method](const T& v) { (obj->*method)(v); };
    }

    // Binds to a member function of an object (value parameter).
    template<typename Obj>
    void bind(Obj* obj, void (Obj::*method)(T)) {
        _onChange = [obj, method](const T& v) { (obj->*method)(v); };
    }
    
    // Disconnect the binded function.
    void unbind() {
        _onChange = nullptr;
    }

    /*---------------------------------------------------
        Connections to functions, called onEmit
    ---------------------------------------------------*/
    // Connect a function to be executed whem emit method is called.
    void connect(std::function<void(const T&)> onEmit) {
        _onEmit = onEmit;
    }

    // Connects to another property of the same type.
    void connect(Property<T>& target) {
        _onEmit = [&target](const T& v) { target.set(v); };
    }

    // Connects to another property with type conversion.
    template<typename U, typename Converter>
    void connect(Property<U>& target, Converter converter) {
        _onEmit = [&target, converter](const T& v) { target.set(converter(v)); };
    }

    // Connects to a member function of an object (const reference parameter).
    template<typename Obj>
    void connect(Obj* obj, void (Obj::*method)(const T&)) {
        _onEmit = [obj, method](const T& v) { (obj->*method)(v); };
    }

    // Connects to a member function of an object (value parameter).
    template<typename Obj>
    void connect(Obj* obj, void (Obj::*method)(T)) {
        _onEmit = [obj, method](const T& v) { (obj->*method)(v); };
    }

    // Emit the property data to the connected function.
    void emit() {
        if (_onEmit) _onEmit(_value);
    }

    // Disconnect the connected function.
    void disconnect() {
        _onEmit = nullptr;
    }

    /*---------------------------------------------------
        Others
    ---------------------------------------------------*/
    // Disconnect the binded and connected functions.
    void disconnectAll() {
        _onChange = nullptr;
        _onEmit = nullptr;
    }
    
private:
    T _value = T();
    std::function<void(const T&)> _onChange;
    std::function<void(const T&)> _onEmit;
    std::mutex _mutex;
};

// Aliases
using Int = Property<int>;
using Float = Property<float>;
using Double = Property<double>;
using String = Property<std::string>;

}