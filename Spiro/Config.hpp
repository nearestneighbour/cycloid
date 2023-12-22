#ifndef SPIRO_CONFIG_HPP
#define SPIRO_CONFIG_HPP

#include <cstdlib>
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

Config::Config(std::string fname){
    std::ifstream f(fname);
    if (!f.is_open()) {
        std::cerr << "Could not load config file " << fname << std::endl; exit(0);
    }

    bool readconf = true;
    std::string wrd, ln;

    while (readconf && f >> wrd) {
        if (wrd == "FPS") {
            f >> FPS;
        } else if (wrd == "WINSZ") {
            f >> WINSZ;
        } else if (wrd == "DURATION") {
            f >> DURATION;
        } else if (wrd == "TAIL") {
            f >> TAIL;
        } else if (wrd == "LIFE") {
            f >> LIFE;
        } else if (wrd == "RESPAWN") {
            RESPAWN = true;
        } else if (wrd == "TRACE") {
            unsigned int r, g, b;
            f >> r >> g >> b;
            TRACE = sf::Color(r, g, b);
        } else { readconf = false; }
    }

    if (readconf) { // reached EOF already
        std::cerr << "Incomplete config file." << std::endl; exit(0);
    }

    if (wrd == "ArrayParams") {

        ParVec par;
        double rr, aa, ff;
        unsigned int cr, cg, cb;
        while (true) {
            if (!(f >> rr >> aa >> ff >> cr >> cg >> cb)) break;
            par.emplace_back(Params{rr, aa, ff, sf::Color(cr, cg, cb)});
        }
        ArrayParams(this, par);

    } else if (wrd == "RandomParams") {

        RandParams par;
        f >> par.depth;
        while (f >> wrd) {
            if (wrd == "D") {
                par.disc = true;
            } else if (wrd == "C") {
                unsigned int cr, cg, cb;
                f >> wrd >> cr >> cg >> cb;
                par.c = sf::Color(cr, cg, cb);
            } else if (wrd == "MINR") {
                f >> par.minr;
            } else if (wrd == "MAXR") {
                f >> par.maxr;
            } else if (wrd == "MINF") {
                f >> par.minf;
            } else if (wrd == "MAXF") {
                f >> par.maxf;
            } else {
                std::cerr << "Invalid RandParams " << wrd << std::endl; exit(0);
            }
        }
        RandomParams(this, par);

    } else if (wrd == "FourierParams") {

        FourParams par;
        f >> par.d >> wrd;
        if (wrd == "C") {
            unsigned int cr, cg, cb;
            f >> cr >> cg >> cb >> wrd;
            par.c = sf::Color(cr, cg, cb);
        }
        if (wrd != "POINTS") { std::cerr << wrd << "no points" << std::endl; exit(0); }
        double xx, yy;
        while (true) {
            if (!(f >> xx >> yy)) break;
            par.pts.emplace_back(std::complex<double>(xx, yy));
        }
        FourierParams(this, par);

    } else {
        std::cerr << "Invalid type " << wrd << std::endl; exit(0);
    }

    print();
}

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
        double f = par.minf + (par.maxf-par.minf) * rand() / (RAND_MAX + 1.0);
        return Params{
            .r = par.minr + (par.maxr-par.minr) * rand() / (RAND_MAX + 1.0),
            .a = rand() / (RAND_MAX + 1.0),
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
        output += par.pts[n] * exp(1.0 * k * n * norm);
    if (abs(output) > 1)
        pv.push_back(Params {
            .r = abs(output), .a = arg(output) / TAU, .f = k * 1.0,
            .c = (par.c == sf::Color::Black) ? random_hue() : par.c
        });
}

sf::Color random_hue() {
    int rgb[] = {0, 255, rand() % 256}, order = rand() % 3, r, g, b;
    if (rand() > (RAND_MAX / 0.5)) {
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
