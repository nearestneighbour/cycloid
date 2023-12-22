#ifndef SPIRO_CONFIG_HPP
#define SPIRO_CONFIG_HPP

#include <cmath>
#include <complex>
#include <algorithm>
#include <string>
#include <vector>
#include <fstream>
#include <functional>
#include <iostream>
#include <SFML/Graphics.hpp>

namespace Spiro {

const double TAU = 6.28318531;

struct Params {
    double r = 0, a = 0, f = 0;
    sf::Color c = sf::Color::Black;
};
struct RandParams {
    double minr = 1, maxr = 10, minf = 1, maxf = 10;
    unsigned int depth = 3;
    bool disc = false;
    sf::Color c = sf::Color::Black;
};
struct FourParams {
    std::vector<std::complex<double>> pts;
    unsigned int d = 0;
    sf::Color c = sf::Color::Black;
};
struct Config {
    int FPS = 30, WINSZ = 800, DEPTH = 3;
    double DURATION = 10.0, TAIL = 1.0, LIFE = 0.5;
    double RESPAWN = false;
    sf::Color TRACE = sf::Color::White;
    std::function<Params(unsigned char)> PF;
    Config() {};
    Config(std::string);
    void print();
};

typedef std::vector<Params> ParVec;
void ArrayParams(Config*, const ParVec&);
void RandomParams(Config*, RandParams&);
void FourierParams(Config*, FourParams&);
void AddFourierPoint(int, int, const FourParams&, ParVec&);
sf::Color random_hue();

void Config::print() {
    std::cout << "FPS: \t\t" << FPS << "\nWINSZ: \t\t" << WINSZ << std::endl;
    std::cout << "DEPTH: \t\t" << DEPTH << "\nDURATION: \t" << DURATION << std::endl;
    std::cout << "TAIL: \t\t" << TAIL << "\nLIFE: \t\t" << LIFE << std::endl;
    std::cout << "RESPAWN: \t" << RESPAWN << "\nTRACE: \t\t";
    std::cout << (int)TRACE.r << " " << (int)TRACE.g << " " << (int)TRACE.b << std::endl;
}

void ArrayParams(Config* conf, const ParVec& par) {
    conf->DEPTH = par.size();
    conf->PF = [par](unsigned char ix) { return par[ix]; };
}

void RandomParams(Config* conf, RandParams& par) {
    conf->DEPTH = par.depth;
    conf->PF = [=](unsigned char ix) {
        double f = par.minf + (par.maxf-par.minf) * std::rand() / (RAND_MAX + 1.0);
        return Params{
            .r = par.minr + (par.maxr-par.minr) * std::rand() / (RAND_MAX + 1.0),
            .a = std::rand() / (RAND_MAX + 1.0),
            .f = par.disc ? std::round(f) : f,
            .c = (par.c == sf::Color::Black) ? random_hue() : par.c
        };
    };
}

void FourierParams(Config* conf, FourParams& par) {
    const int N = par.pts.size();
    if (par.d == 0) par.d = N;

    std::complex<double> output, norm(0, -TAU / N);
    ParVec pv;
    for (int k = 1; k < N/2; k++) { // center spiro by starting at k=1
        AddFourierPoint(N, k, par, pv);
        if (k > 0 && pv.size() < par.d)
            AddFourierPoint(N, -k, par, pv);
        if (pv.size() == par.d) break;
    }
    ArrayParams(conf, pv);
}

void AddFourierPoint(int N, int k, const FourParams& par, ParVec& pv) {
    std::complex<double> output(0, 0), norm(0, -TAU / N);
    for (int n = 0; n < N; n++)
        output += par.pts[n] * std::exp(1.0 * k * n * norm);
    if (std::abs(output) > 1)
        pv.push_back(Params {
            .r = std::abs(output), .a = std::arg(output) / TAU, .f = k * 1.0,
            .c = (par.c == sf::Color::Black) ? random_hue() : par.c
        });
}

sf::Color random_hue() {
    int rgb[] = {0, 255, std::rand() % 256}, order = std::rand() % 3, r, g, b;
    if (std::rand() > (RAND_MAX / 0.5)) {
        r = rgb[(order + 0) % 3];
        g = rgb[(order + 1) % 3];
        b = rgb[(order + 2) % 3];
    } else {
        r = rgb[(order + 0) % 3];
        g = rgb[(order + 2) % 3];
        b = rgb[(order + 1) % 3];
    }
    return sf::Color(r, g, b);
}

}

#endif
