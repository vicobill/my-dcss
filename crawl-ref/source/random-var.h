#pragma once

#include <vector>

using std::vector;

typedef int (*weight_func)(int val);

/*
 * It is assumed that start <= val < end are tight bounds, i.e.,
 * that start and end-1 have positive weights. This could be
 * changed if a reason turns up.
 */

class RandomVar
{
    int start, end;           // can take values with start <= val < end
    vector<int> weights;
    int total;                // sum of weights

public:
    explicit RandomVar(int c);
    RandomVar(int s, int e, weight_func w_ = nullptr);
    RandomVar(int s, int e, vector<int> ws);

    RandomVar(const RandomVar &) = default;
    RandomVar(RandomVar &&) = default;
    RandomVar& operator=(const RandomVar&) = default;
    RandomVar& operator=(RandomVar&&) = default;

    int weight(int val) const;
    int roll() const;        // evaluate the random variable

    double expected() const; // expected value
    int min() const;
    int max() const;

protected:
    void init_weights(weight_func w);
    void reduce_weights();
    void init();
    int roll2val(int r) const;

    bool weights_divisible_by(int factor) const;
};

RandomVar operator+(const RandomVar& x, const RandomVar& y);
RandomVar negate(const RandomVar& x);
RandomVar operator-(const RandomVar& x, const RandomVar& y);
const RandomVar& operator+=(RandomVar& x, const RandomVar& y);
const RandomVar& operator-=(RandomVar& x, const RandomVar& y);
RandomVar operator/(const RandomVar& x, int d);
RandomVar operator*(const RandomVar& x, int d);
RandomVar div_rand_round(const RandomVar& x, int d);

namespace rv
{
    RandomVar max(const RandomVar& x, const RandomVar& y);
    RandomVar min(const RandomVar& x, const RandomVar& y);
    RandomVar roll_dice(int d, int n);
    RandomVar random2(int n);
}
