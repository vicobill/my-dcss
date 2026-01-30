#include "AppHdr.h"

#include "random-var.h"

#include "random.h"

// TODO: the design of this class, together with c++ operator eval order
// indeterminacy, is more or less a bad idea with the goal of deterministic
// seeding. It possibly should be removed.

RandomVar::RandomVar(int c)
    : start(c), end(c+1)
{
    weights.push_back(1);
    init();
}

RandomVar::RandomVar(int s, int e, weight_func w)
    : start(s), end(e)
{
    init_weights(w);
    init();
}

RandomVar::RandomVar(int s, int e, vector<int> ws)
    : start(s), end(e), weights(ws)
{
    ASSERT(weights.size() == static_cast<uint32_t>(end - start));
    init();
}

int RandomVar::weight(int val) const
{
    if (val < start || val >= end)
        return 0;
    return weights[val - start];
}

void RandomVar::init_weights(weight_func w)
{
    ASSERT(weights.empty());
    for (int v = start; v < end; ++v)
        weights.push_back(w ? (*w)(v) : 1);
}

bool RandomVar::weights_divisible_by(int factor) const
{
    for (int weight : weights)
        if (weight % factor != 0)
            return false;
    return true;
}

// Sloppy algorithm to losslessly downscale weights
void RandomVar::reduce_weights()
{
    static const vector<int> primes = {2, 3, 5, 7}; // almost every prime! wow!
    for (int prime : primes)
        while (weights_divisible_by(prime))
            for (int &weight : weights)
                weight /= prime;
}

void RandomVar::init()
{
    reduce_weights();

    int64_t sum = 0;
    for (int v = start; v < end; ++v)
        sum += weight(v);

    if (sum <= (int64_t) INT_MAX)
        total = (int) sum;
    else
    {
        // The total is too big: rescale all entries by 256.
        ASSERT(sum <= 256 * (int64_t) INT_MAX);

        total = 0;

        const int length = weights.size();
        int first_nonzero = -1;
        int last_nonzero = -1;
        for (int i = 0; i < length; ++i)
        {
            weights[i] /= 256;
            total += weights[i];

            if (first_nonzero < 0 && weights[i] > 0)
                first_nonzero = i;
            if (weights[i] > 0)
                last_nonzero = i;
        }
        ASSERT(first_nonzero >= 0 && last_nonzero >= 0);

        // Weights that rounded to zero should be dropped.
        weights.erase(weights.begin() + last_nonzero + 1, weights.end());
        weights.erase(weights.begin(), weights.begin() + first_nonzero);
        start += first_nonzero;
        end -= (length - last_nonzero - 1);
    }

    ASSERT(total > 0);
    ASSERT(weight(start) > 0);
    ASSERT(weight(end - 1) > 0);
}

int RandomVar::roll2val(int r) const
{
    ASSERT(0 <= r);
    ASSERT(r < total);
    int v = start;
    int w = weight(v);
    while (r >= w)
    {
        v++;
        w += weight(v);
    }
    return v;
}

int RandomVar::roll() const
{
    return roll2val(random2(total));
}

int RandomVar::max() const
{
    return end - 1;
}

int RandomVar::min() const
{
    return start;
}

double RandomVar::expected() const
{
    double ev = 0;
    for (int i = start; i < end; ++i)
        ev += i * weight(i) / (double)total;
    return ev;
}

//////////////////////////////////

RandomVar operator+(const RandomVar& x, const RandomVar& y)
{
    int start = x.min();
    start += y.min(); // force a sequence point
    int end = x.max();
    end += y.max() + 1; // force a sequence point
    vector<int> weights(end - start, 0);

    for (int vx = x.min(); vx <= x.max(); ++vx)
        for (int vy = y.min(); vy <= y.max(); ++vy)
            weights[vx + vy - start] += x.weight(vx) * y.weight(vy);

    return RandomVar(start, end, weights);
}

RandomVar negate(const RandomVar& x)
{
    const int start = -x.max();
    const int end = -x.min() + 1;
    vector<int> weights(end - start, 0);

    for (int v = x.min(); v <= x.max(); ++v)
        weights[-v - start] = x.weight(v);

    return RandomVar(start, end, weights);
}

RandomVar operator-(const RandomVar& x, const RandomVar& y)
{
    return x + ::negate(y);
}

const RandomVar& operator+=(RandomVar& x, const RandomVar& y)
{
    x = x + y;
    return x;
}

const RandomVar& operator-=(RandomVar& x, const RandomVar& y)
{
    x = x - y;
    return x;
}

RandomVar operator/(const RandomVar& x, int d)
{
    const int start = x.min() / d;
    const int end = x.max() / d + 1;
    vector<int> weights(end - start, 0);

    for (int v = x.min(); v <= x.max(); ++v)
        weights[v / d - start] += x.weight(v);

    return RandomVar(start, end, weights);
}

RandomVar operator*(const RandomVar& x, int d)
{
    const int start = x.min() * d;
    const int end = x.max() * d + 1;
    vector<int> weights(end - start, 0);

    for (int v = x.min(); v <= x.max(); ++v)
        weights[v * d - start] = x.weight(v);

    return RandomVar(start, end, weights);
}

RandomVar div_rand_round(const RandomVar& x, int d)
{
    // The rest is much simpler if we can assume d is positive.
    if (d < 0)
        return ::negate(div_rand_round(x, -d));
    ASSERT(d != 0);

    // Round start down and end up, not both towards zero.
    const int x_min1 = x.min(); // force sequence points...
    const int x_min2 = x.min();
    const int x_max1 = x.max();
    const int x_max2 = x.max();
    const int start = (x_min1 - (x_min2 < 0 ? d - 1 : 0)) / d;
    const int end   = (x_max1 + (x_max2 > 0 ? d - 1 : 0)) / d + 1;
    vector<int> weights(end - start, 0);

    for (int v = x.min(); v <= x.max(); ++v)
    {
        const int rem = abs(v % d);
        weights[v / d - start] += x.weight(v) * (d - rem);
        if (rem != 0) // guarantees sgn(v) != 0 too
            weights[v / d + sgn(v) - start] += x.weight(v) * rem;
    }

    return RandomVar(start, end, weights);
}

RandomVar rv::max(const RandomVar& x, const RandomVar& y)
{
    const int x_min = x.min(); // force sequence points...
    const int y_min = y.min();
    const int x_max = x.max();
    const int y_max = y.max();
    const int start = ::max(x_min, y_min);
    const int end = ::max(x_max, y_max) + 1;
    vector<int> weights(end - start, 0);

    for (int vx = x.min(); vx <= x.max(); ++vx)
        for (int vy = y.min(); vy <= y.max(); ++vy)
            weights[::max(vx, vy) - start] += x.weight(vx) * y.weight(vy);

    return RandomVar(start, end, weights);
}

RandomVar rv::min(const RandomVar& x, const RandomVar& y)
{
    const int x_min = x.min(); // force sequence points...
    const int y_min = y.min();
    const int x_max = x.max();
    const int y_max = y.max();
    const int start = ::min(x_min, y_min);
    const int end = ::min(x_max, y_max) + 1;
    vector<int> weights(end - start, 0);

    for (int vx = x.min(); vx <= x.max(); ++vx)
        for (int vy = y.min(); vy <= y.max(); ++vy)
            weights[::min(vx, vy) - start] += x.weight(vx) * y.weight(vy);

    return RandomVar(start, end, weights);
}

RandomVar rv::roll_dice(int d, int n)
{
    if (n <= 0)
        return RandomVar(0);
    RandomVar x(0);
    for (int i = 0; i < d; ++i)
        x += RandomVar(1, n+1);
    return x;
}

RandomVar rv::random2(int n)
{
    return RandomVar(0, std::max(n, 1));
}
