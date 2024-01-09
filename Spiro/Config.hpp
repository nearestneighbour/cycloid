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
#include "utils.hpp"

namespace Spiro {

struct Params {
    double r = 0, a = 0, f = 0;
    sf::Color c = sf::Color::Black;
};

struct BaseConfig {
    int FPS = 30, WINSZ = 800, DEPTH = 0;
    double DURATION = 10.0, TAIL = 1.0, LIFE = 0.5;
    bool RESPAWN = false;
    sf::Color TRACE = sf::Color::White;

    BaseConfig(std::ifstream& F) {
        std::string wrd;
        int pos = F.tellg();
        while (F >> wrd) {
            if      (wrd == "FPS")      F >> FPS;
            else if (wrd == "WINSZ")    F >> WINSZ;
            else if (wrd == "DURATION") F >> DURATION;
            else if (wrd == "TAIL")     F >> TAIL;
            else if (wrd == "LIFE")     F >> LIFE;
            else if (wrd == "RESPAWN")  RESPAWN = true;
            else if (wrd == "TRACE")    TRACE = read_color(F);
            else { F.seekg(pos); break; }
            pos = F.tellg();
        }
    }
    void print() {
        std::cout << "FPS: \t\t" << FPS << "\nWINSZ: \t\t" << WINSZ << '\n';
        std::cout << "DEPTH: \t\t" << DEPTH << "\nDURATION: \t" << DURATION << '\n';
        std::cout << "TAIL: \t\t" << TAIL << "\nLIFE: \t\t" << LIFE << '\n';
        std::cout << "RESPAWN: \t" << RESPAWN << "\nTRACE: \t\t";
        std::cout << (int)TRACE.r << " " << (int)TRACE.g << " " << (int)TRACE.b << '\n';
    }
    virtual Params operator()(int) const = 0;
};

class ArrayConfig : public BaseConfig {
    std::vector<Params> pv;
public:
    ArrayConfig(std::ifstream& F) : BaseConfig(F) {
        double rr, aa, ff;
        while (true) {
            if (!(F >> rr >> aa >> ff)) break;
            pv.emplace_back(Params{rr, aa, ff, read_color(F)});
        }
        DEPTH = pv.size();
    }
    Params operator()(int i) const override { return pv[i]; }
};

class RandomConfig : public BaseConfig {
    double minr = 1, maxr = 10, minf = 1, maxf = 10;
    bool discrete = false;
    sf::Color c = sf::Color::Black;
public:
    RandomConfig(std::ifstream& F) : BaseConfig(F) {
        std::string wrd;
        while (F >> wrd) {
            if      (wrd == "D")    discrete = true;
            else if (wrd == "N")    F >> DEPTH;
            else if (wrd == "C")    c = read_color(F);
            else if (wrd == "MINR") F >> minr;
            else if (wrd == "MAXR") F >> maxr;
            else if (wrd == "MINF") F >> minf;
            else if (wrd == "MAXF") F >> maxf;
            else error("Invalid parameter " + wrd);
        }
    }
    Params operator()(int i) const override {
        double freq = minf + (maxf-minf) * std::rand() / (RAND_MAX + 1.0);
        return Params {
            .r = minr + (maxr-minr) * std::rand() / (RAND_MAX + 1.0),
            .a = std::rand() / (RAND_MAX + 1.0),
            .f = discrete ? std::round(freq) : freq,
            .c = (c == sf::Color::Black) ? random_hue() : c,
        };
    }
};

class FourierConfig : public BaseConfig {
    typedef std::vector<std::complex<double>> cvec;
    cvec comp;
    std::vector<int> freq;
    int maxd = 0;
    sf::Color c = sf::Color::Black;
    void add_point(int, int, cvec&);
public:
    FourierConfig(std::ifstream&);
    Params operator()(int i) const override {
        return Params {
            .r = std::abs(comp[i]),
            .a = std::arg(comp[i]) / TAU,
            .f = freq[i] * 1.0,
            .c = (c == sf::Color::Black) ? random_hue() : c,
        };
    }
};

FourierConfig::FourierConfig(std::ifstream& F) : BaseConfig(F) {
    std::string wrd;
    while (F >> wrd) {
        if      (wrd == "IMAGE")  break;
        else if (wrd == "N")      F >> maxd;
        else if (wrd == "C")      c = read_color(F);
        else if (F.eof())         error("Incomplete config file");
        else                      error("Unknown parameter " + wrd);
    }

    double xx, yy;
    cvec pts;
    while (true) {
        if (!(F >> xx >> yy)) break;
        pts.emplace_back(std::complex<double>(xx, yy));
    }
    int N = pts.size();
    if (maxd == 0) maxd = N;
    for (int k = 1; k < N/2; k++) { // center spiro by starting at k=1
        add_point(N, k, pts);
        if (k > 0 && comp.size() < maxd)
            add_point(N, -k, pts);
        if (comp.size() == maxd) break;
    }
    DEPTH = comp.size();
}

void FourierConfig::add_point(int N, int k, cvec& pts) {
    std::complex<double> output(0, 0), norm(0, -TAU / N);
    for (int n = 0; n < N; n++)
        output += pts[n] * std::exp(1.0 * k * n * norm);
    if (std::abs(output) > 1) { // radius cutoff in px
        comp.push_back(output);
        freq.push_back(k);
    }
}

BaseConfig* LoadConfig(std::string fname) {
    std::ifstream F(fname);
    if (!F.is_open())
        error("Could not load config file " + fname);

    std::string type; F >> type;
    if      (type == "Array")      return new ArrayConfig(F);
    else if (type == "Random")     return new RandomConfig(F);
    else if (type == "Fourier")    return new FourierConfig(F);

    error("Invalid type " + type);
    return NULL;
}

}

#endif
