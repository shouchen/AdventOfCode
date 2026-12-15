#include <vector>
#include <numeric>

template<typename Z = long long>
struct rational
{
    Z num = 0;
    Z den = 1;

    rational() = default;

    rational(Z n) : num(n), den(1) {}

    rational(Z n, Z d) : num(n), den(d) { normalize(); }

    void normalize()
    {
        if (den < 0) { den = -den; num = -num; }
        if (den == 0) { num = 1; return; }
        Z g = std::gcd(num, den);
        if (g != 0) { num /= g; den /= g; }
    }

    bool is_zero() const { return num == 0; }

    rational operator-() const { return rational(-num, den); }

    rational &operator+=(const rational &o)
    {
        num = num * o.den + o.num * den;
        den *= o.den;
        normalize();
        return *this;
    }

    rational &operator-=(const rational &o)
    {
        num = num * o.den - o.num * den;
        den *= o.den;
        normalize();
        return *this;
    }

    rational &operator*=(const rational &o)
    {
        num *= o.num;
        den *= o.den;
        normalize();
        return *this;
    }

    rational &operator/=(const rational &o)
    {
        num *= o.den;
        den *= o.num;
        normalize();
        return *this;
    }

    friend rational operator+(rational a, const rational &b) { return a += b; }
    friend rational operator-(rational a, const rational &b) { return a -= b; }
    friend rational operator*(rational a, const rational &b) { return a *= b; }
    friend rational operator/(rational a, const rational &b) { return a /= b; }
};

template<typename T>
struct matrix
{
    int rows = 0, cols = 0;

    std::vector<T> data;

    matrix() = default;

    matrix(int r, int c) : rows(r), cols(c), data(r *c) {}

    matrix(int r, int c, T v) : rows(r), cols(c), data(r *c, v) {}

    T &operator()(int r, int c) { return data[r * cols + c]; }

    const T &operator()(int r, int c) const { return data[r * cols + c]; }

    void swap_rows(int a, int b)
    {
        if (a == b) return;
        for (auto c = 0; c < cols; c++)
            std::swap((*this)(a, c), (*this)(b, c));
    }
};

template<typename Z>
auto rref(matrix<rational<Z>> &A)
{
    auto rows = A.rows, cols = A.cols, lead = 0;
    auto rank = 0;

    for (auto r = 0; r < rows && lead < cols; r++)
    {
        auto pivot = r;
        while (pivot < rows && A(pivot, lead).is_zero())
            pivot++;

        if (pivot == rows)
        {
            lead++;
            --r;
            continue;
        }

        A.swap_rows(r, pivot);

        auto div = A(r, lead);
        for (auto c = 0; c < cols; c++)
            A(r, c) /= div;

        for (auto rr = 0; rr < rows; rr++)
        {
            if (rr == r) continue;
            auto f = A(rr, lead);
            if (f.is_zero()) continue;
            for (auto c = 0; c < cols; c++)
                A(rr, c) -= f * A(r, c);
        }

        lead++;
        rank++;
    }

    return rank;
}

template<typename Z>
matrix<rational<Z>> augment(const matrix<rational<Z>> &A, const std::vector<rational<Z>> &b)
{
    matrix<rational<Z>> out(A.rows, A.cols + 1);
    for (auto r = 0; r < A.rows; r++)
    {
        for (auto c = 0; c < A.cols; c++)
            out(r, c) = A(r, c);

        out(r, A.cols) = b[r];
    }
    return out;
}

template<typename Z>
struct linear_solution
{
    bool inconsistent = false;
    int n_vars = 0;

    std::vector<rational<Z>> particular;
    std::vector<std::vector<rational<Z>>> dirs;

    std::vector<int> pivot_col_by_row;
    std::vector<bool> is_pivot;
    std::vector<int> free_cols;
};

template<typename Z>
linear_solution<Z> extract_solution(const matrix<rational<Z>> &Ab)
{
    linear_solution<Z> sol;
    auto rows = Ab.rows, n_vars = Ab.cols - 1;
    sol.n_vars = n_vars;

    sol.particular.assign(n_vars, rational<Z>(0));
    sol.pivot_col_by_row.assign(rows, -1);
    sol.is_pivot.assign(n_vars, false);

    for (auto r = 0; r < rows; r++)
    {
        auto c = 0;
        while (c < n_vars && Ab(r, c).is_zero()) c++;

        if (c == n_vars)
        {
            if (!Ab(r, n_vars).is_zero())
            {
                sol.inconsistent = true;
                return sol;
            }
        }
        else
        {
            sol.pivot_col_by_row[r] = c;
            sol.is_pivot[c] = true;
        }
    }

    for (auto c = 0; c < n_vars; c++)
        if (!sol.is_pivot[c])
            sol.free_cols.push_back(c);

    for (auto r = 0; r < rows; r++)
    {
        auto pc = sol.pivot_col_by_row[r];
        if (pc >= 0)
            sol.particular[pc] = Ab(r, n_vars);
    }

    auto k = sol.free_cols.size();
    sol.dirs.resize(k);

    for (auto j = 0; j < k; j++)
    {
        auto f = sol.free_cols[j];
        std::vector<rational<Z>> dir(n_vars, rational<Z>(0));
        dir[f] = rational<Z>(1);

        for (auto r = 0; r < rows; r++)
        {
            auto pc = sol.pivot_col_by_row[r];
            if (pc >= 0)
                dir[pc] -= Ab(r, f);
        }

        sol.dirs[j] = dir;
    }

    return sol;
}