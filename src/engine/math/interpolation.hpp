#ifndef INTERPOLATION_HPP
#define INTERPOLATION_HPP

namespace Engine {
struct Interpolation {
    typedef int Method_UnderlyingType;
    enum Method : Method_UnderlyingType { BLOCK = -1,
                                          LINEAR = 0,
                                          HERMITE,
                                          CATMULL,
                                          BEZIER };
    template <typename T>
    static T Block(const T &s, const T &e, float t) {
        return t == 1.f ? e : s;
    }
    template <typename T>
    static T Linear(const T &s, const T &e, float t) {
        return s + (e - s) * t;
    }
    template <typename T>
    static T Hermite(const T &p0, const T &t0, const T &p1, const T &t1, float t) {
        const float t2 = t * t;
        const float t3 = t2 * t;
        return (2.f * t3 - 3.f * t2 + 1.f) * p0 + (t3 - 2.f * t2 + t) * t0 + (-2.f * t3 + 3.f * t2) * p1 + (t3 - t2) * t1;
    }
    template <typename T>
    static T Catmull(const T &p0, const T &p1, const T &p2, const T &p3, float t) {
        const float t2 = t * t;
        const float t3 = t2 * t;

        const float f1 = -t3 + 2 * t2 - t;
        const float f2 = 3 * t3 - 5 * t2 + 2;
        const float f3 = -3 * t3 + 4 * t2 + t;
        const float f4 = t3 - t2;

        return (f1 * p0 + f2 * p1 + f3 * p2 + f4 * p3) / 2.f;
    }
    template <typename T>
    static T Bezier(const T &p0, const T &m0, const T &m1, const T &p1, float t) {
        const float s1 = 1.f - t;
        const float s2 = s1 * s1;
        const float s3 = s2 * s1;
        const float t2 = t * t;
        const float t3 = t2 * t;
        return s3 * p0 + 3 * s2 * t * m0 + 3 * s1 * t2 * m1 + t3 * p1;
    }
    template <typename T>
    static T HermiteDerivative(const T &p0, const T &t0, const T &p1, const T &t1, float t) {
        const float t_2 = t * t;
        return (6.f * t_2 - 6.f * t) * p0 + (3.f * t_2 - 4.f * t + 1.f) * t0 + (-6.f * t_2 + 6.f * t) * p1 + (3.f * t_2 - 2.f * t) * t1;
    }
    template <typename T>
    static T HermiteDerivative2(const T &p0, const T &t0, const T &p1, const T &t1, float t) {
        return (12.f * t - 6.f) * p0 + (6.f * t + 4.f) * t0 + (-12.f * t + 6.f) * p1 + (6.f * t - 2.f) * t1;
    }
    template <typename T>
    static T CatmullDerivative(const T &p0, const T &p1, const T &p2, const T &p3, float t) {
        const float t2 = t * t;

        const float f1 = -3.f * t2 + 4.f * t - 1.f;
        const float f2 = 9.f * t2 - 10.f * t;
        const float f3 = -9.f * t2 + 8.f * t + 1.f;
        const float f4 = 3.f * t2 - 2.f * t;

        return (f1 * p0 + f2 * p1 + f3 * p2 + f4 * p3) / 2.f;
    }
    template <typename T>
    static T CatmullDerivative2(const T &p0, const T &p1, const T &p2, const T &p3, float t) {
        const float f1 = -6.f * t + 4.f;
        const float f2 = 18.f * t - 10.f;
        const float f3 = -18.f * t + 8.f;
        const float f4 = 6.f * t - 2.f;

        return (f1 * p0 + f2 * p1 + f3 * p2 + f4 * p3) / 2.f;
    }
    template <typename T>
    static T BezierDerivative(const T &p0, const T &m0, const T &m1, const T &p1, float t) {
        const float t2 = t * t;
        const float s3 = 3.f + 6.f * t - 3.f * t2;
        return s3 * p0 + 3.f * (1.f - 4.f * t + 3.f * t2) * m0 + 3 * (2.f * t - 3.f * t2) * m1 + 3.f * t2 * p1;
    }
    template <typename T>
    static T BezierDerivative2(const T &p0, const T &m0, const T &m1, const T &p1, float t) {
        const float s3 = 6.f - 6.f * t;
        return s3 * p0 + 3 * (-4.f + 6.f * t) * m0 + 3 * (2.f - 6.f * t) * m1 + 6.f * t * p1;
    }
};

ENUM_NAME_DECL(Interpolation::Method)

} // namespace Engine

JSON_PARSE_OVERLOAD_DECL(Engine::Interpolation::Method)

#endif