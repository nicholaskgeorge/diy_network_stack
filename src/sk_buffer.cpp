#include <atomic>
#include <cstdint>
#include <cstring>
#include <memory>
#include <stdexcept>

class SkBuff {
public:
    //Allocate a new socket buffer
    static std::shared_ptr<SkBuff> allocate(size_t capacity){
        return std::shared_ptr<SkBuff>(new SkBuff(capacity));
    }
    
    //Reserve headroom
    void reserve (size_t len) {
        if (len > headroom()) throw std::runtime_error("not enough space to reserve");
        data_ += len;
        tail_ += len;
    }

    // Push header: move data pointer backwards
    uint8_t* push(size_t len){
        if (len > headroom()) throw std::runtime_error("no headroom");
        data_ -= len;
        return data_;
    }

    // Pull header: consume bytes from front
    void pull(size_t len){
        if (len > size()) throw std::runtime_error("pull past data");
        data_ += len;
    }

    // put payload at the tail
    uint8_t* put(size_t len){
        if (len > tailroom()) throw std::runtime_error("no tailroom");
        uint8_t* ptr = tail_;
        tail_ += len;
        return ptr;
    }

    void trim(size_t len){
        if (len > size())  throw std::runtime_error("trim past size");
        tail_ -= len;
    }

    size_t headroom() const { return static_cast<size_t>(data_ - buffer_.get()); }
    size_t tailroom() const { return static_cast<size_t>((buffer_.get() + capacity_) - tail_); }
    size_t size() const { return static_cast<size_t>(tail_ - data_); }
    uint8_t* data() const { return data_; }
    uint8_t* tail() const { return tail_; }
    size_t capacity() const { return capacity_; }

    private:
        explicit SkBuff(size_t capacity)
            : capacity_(capacity),
            buffer_(new uint8_t[capacity_], std::default_delete<uint8_t[]>()),
            data_(buffer_.get()),
            tail_(buffer_.get()) {}

        size_t capacity_;
        std::unique_ptr<uint8_t[]> buffer_;
        uint8_t* data_;
        uint8_t* tail_;
    };