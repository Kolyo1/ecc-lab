#include "NonceReuseAttack.h"
#include "core/hash/SHA256.h"
#include "core/random/SecureRandom.h"
#include "core/protocols/ECDSA.h"

namespace ecc {

static BigInt toBigInt(const std::vector<unsigned char>& bytes) {
    BigInt r("0");
    for (unsigned char b : bytes) r = r * BigInt("256") + BigInt(std::to_string(b));
    return r;
}

void NonceReuseAttack::prepare(const AttackConfig& cfg) {
    const BigInt& n = curve_->params().n;
    const Point& G = curve_->params().G;

    targetPublicKey_ = cfg.targetPublicKey;

    m1_ = "message one";
    m2_ = "message two";

    auto ecdsa = std::dynamic_pointer_cast<ECDSA>(protocol_);
    if (ecdsa && ecdsa->isDeterministic()) {
        defenseActive_ = true;
        return;
    }

    // Generate nonce k. Retry if kDen == 0 (z1 == z2 mod n) or r_ == 0,
    // since both would cause division by zero in execute().
    while (true) {
        BigInt k = SecureRandom().inRange(BigInt("1"), n - BigInt("1"));

        Point R = curve_->scalarMul(k, G);
        r_ = R.x % n;

        Sha256 h1; h1.update(m1_); auto d1 = h1.finalize();
        z1_ = toBigInt(d1) % n;

        Sha256 h2; h2.update(m2_); auto d2 = h2.finalize();
        z2_ = toBigInt(d2) % n;

        BigInt kDen = (z1_ - z2_) % n;
        if (kDen < BigInt("0")) kDen = kDen + n;

        if (r_ == BigInt("0") || kDen == BigInt("0")) {
            continue;  // retry with a new nonce
        }

        s1_ = (k.modInverse(n) * (z1_ + r_ * cfg.targetKey)) % n;
        s2_ = (k.modInverse(n) * (z2_ + r_ * cfg.targetKey)) % n;
        break;
    }
}

void NonceReuseAttack::execute() {
    if (defenseActive_) {
        success_ = false;
        recoveredD_ = BigInt("0");
        return;
    }

    const BigInt& n = curve_->params().n;

    BigInt kNum = (z1_ - z2_) % n;
    if (kNum < BigInt("0")) kNum = kNum + n;
    BigInt kDen = (s1_ - s2_) % n;
    if (kDen < BigInt("0")) kDen = kDen + n;
    if (kDen == BigInt("0")) { success_ = false; recoveredD_ = BigInt("0"); return; }
    BigInt k = (kNum * kDen.modInverse(n)) % n;

    BigInt dNum = (s1_ * k - z1_) % n;
    if (dNum < BigInt("0")) dNum = dNum + n;
    BigInt dDen = r_ % n;
    if (dDen == BigInt("0")) { success_ = false; recoveredD_ = BigInt("0"); return; }
    recoveredD_ = (dNum * dDen.modInverse(n)) % n;
}

void NonceReuseAttack::analyze() {
    if (defenseActive_) {
        success_ = false;
        return;
    }
    Point Q = curve_->scalarMul(recoveredD_, curve_->params().G);
    success_ = (Q.x == targetPublicKey_.x && Q.y == targetPublicKey_.y);
}

AttackResult NonceReuseAttack::report() {
    AttackResult r;
    r.success = success_;
    r.recoveredKey = recoveredD_;
    r.steps = defenseActive_
        ? std::vector<std::string>{"Defense active: deterministic nonce, no reuse to exploit"}
        : std::vector<std::string>{"k = (z1-z2)/(s1-s2)", "d = (s1*k - z1)/r"};
    return r;
}

std::string NonceReuseAttack::name() const { return "NonceReuse"; }

} // namespace ecc
