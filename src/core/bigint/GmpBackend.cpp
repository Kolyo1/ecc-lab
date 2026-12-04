#include "GmpBackend.h"
#include <stdexcept>
#include <string>
#include <sstream>
#include <algorithm>

namespace ecc {

GmpBackend::GmpBackend() {
    mpz_init(value_);
}

GmpBackend::GmpBackend(const std::string& s, int base) {
    mpz_init(value_);
    mpz_set_str(value_, s.c_str(), base);
}

GmpBackend::GmpBackend(const GmpBackend& other) {
    mpz_init(value_);
    mpz_set(value_, other.value_);
}

GmpBackend::GmpBackend(GmpBackend&& other) noexcept {
    mpz_init(value_);
    mpz_swap(value_, other.value_);
}

GmpBackend& GmpBackend::operator=(const GmpBackend& other) {
    if (this != &other) {
        mpz_set(value_, other.value_);
    }
    return *this;
}

GmpBackend& GmpBackend::operator=(GmpBackend&& other) noexcept {
    if (this != &other) {
        mpz_swap(value_, other.value_);
    }
    return *this;
}

GmpBackend::~GmpBackend() {
    mpz_clear(value_);
}

void GmpBackend::fromString(const std::string& s, int base) {
    mpz_set_str(value_, s.c_str(), base);
}

std::string GmpBackend::toString(int base) const {
    char* s = mpz_get_str(nullptr, base, value_);
    std::string result(s);
    free(s);
    return result;
}

std::unique_ptr<IBigIntBackend> GmpBackend::clone() const {
    return std::make_unique<GmpBackend>(*this);
}

void GmpBackend::add(const IBigIntBackend& rhs) {
    const auto& other = dynamic_cast<const GmpBackend&>(rhs);
    mpz_add(value_, value_, other.value_);
}

void GmpBackend::sub(const IBigIntBackend& rhs) {
    const auto& other = dynamic_cast<const GmpBackend&>(rhs);
    mpz_sub(value_, value_, other.value_);
}

void GmpBackend::mul(const IBigIntBackend& rhs) {
    const auto& other = dynamic_cast<const GmpBackend&>(rhs);
    mpz_mul(value_, value_, other.value_);
}

void GmpBackend::divmod(const IBigIntBackend& d, IBigIntBackend& q, IBigIntBackend& r) const {
    const auto& dd = dynamic_cast<const GmpBackend&>(d);
    auto& qq = dynamic_cast<GmpBackend&>(q);
    auto& rr = dynamic_cast<GmpBackend&>(r);
    mpz_tdiv_qr(qq.value_, rr.value_, value_, dd.value_);
}

void GmpBackend::modPow(const IBigIntBackend& e, const IBigIntBackend& m) {
    const auto& ee = dynamic_cast<const GmpBackend&>(e);
    const auto& mm = dynamic_cast<const GmpBackend&>(m);
    mpz_powm(value_, value_, ee.value_, mm.value_);
}

void GmpBackend::modInverse(const IBigIntBackend& m) {
    const auto& mm = dynamic_cast<const GmpBackend&>(m);
    mpz_invert(value_, value_, mm.value_);
}

int GmpBackend::compare(const IBigIntBackend& rhs) const {
    const auto& other = dynamic_cast<const GmpBackend&>(rhs);
    return mpz_cmp(value_, other.value_);
}

bool GmpBackend::testBit(std::size_t i) const {
    return mpz_tstbit(value_, static_cast<unsigned long>(i)) != 0;
}

void GmpBackend::shiftRight(std::size_t n) {
    mpz_fdiv_q_2exp(value_, value_, static_cast<unsigned long>(n));
}

void GmpBackend::shiftLeft(std::size_t n) {
    mpz_mul_2exp(value_, value_, static_cast<unsigned long>(n));
}

std::size_t GmpBackend::bitLength() const {
    return mpz_sizeinbase(value_, 2);
}

} // namespace ecc
