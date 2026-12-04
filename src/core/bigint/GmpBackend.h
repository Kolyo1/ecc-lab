#pragma once
#include "IBigIntBackend.h"
#include <gmp.h>
#include <memory>
#include <string>

namespace ecc {

class GmpBackend : public IBigIntBackend {
public:
    GmpBackend();
    explicit GmpBackend(const std::string& s, int base);
    GmpBackend(const GmpBackend& other);
    GmpBackend(GmpBackend&& other) noexcept;
    GmpBackend& operator=(const GmpBackend& other);
    GmpBackend& operator=(GmpBackend&& other) noexcept;
    ~GmpBackend();
    void fromString(const std::string& s, int base) override;
    std::string toString(int base) const override;
    std::unique_ptr<IBigIntBackend> clone() const override;
    void add(const IBigIntBackend& rhs) override;
    void sub(const IBigIntBackend& rhs) override;
    void mul(const IBigIntBackend& rhs) override;
    void divmod(const IBigIntBackend& d, IBigIntBackend& q, IBigIntBackend& r) const override;
    void modPow(const IBigIntBackend& e, const IBigIntBackend& m) override;
    void modInverse(const IBigIntBackend& m) override;
    int compare(const IBigIntBackend& rhs) const override;
    bool testBit(std::size_t i) const override;
    void shiftRight(std::size_t n) override;
    void shiftLeft(std::size_t n) override;
    std::size_t bitLength() const override;
private:
    mpz_t value_;
};

} // namespace ecc
