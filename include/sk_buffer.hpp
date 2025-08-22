#pragma once
#include <cstddef>
#include <cstdint>
#include <memory>

class SkBuff {
public:
    using Ptr = std::shared_ptr<SkBuff>;
    static Ptr allocate(size_t capacity);

    void reserve(size_t len);
    uint8_t* push(size_t len);
    void pull(size_t len);
    uint8_t* put(size_t len);
    void trim(size_t len);

    size_t headroom() const;
    size_t tailroom() const;
    size_t size() const;
    uint8_t* data() const;
    uint8_t* tail() const;
    size_t capacity() const;

private:
    explicit SkBuff(size_t capacity);
    size_t capacity_;
    std::unique_ptr<uint8_t[]> buffer_;
    uint8_t* data_;
    uint8_t* tail_;
};