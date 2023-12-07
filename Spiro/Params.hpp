#ifndef SPIRO_PARAMS_HPP
#define SPIRO_PARAMS_HPP

#include <cstdlib>
#include <cmath>
#include <complex>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <functional>
#include <SFML/Graphics.hpp>

namespace Spiro {

const double PI = 3.14159265;
sf::Color random_hue();

struct ParStruct {
    double r = 0, a = 0, f = 0;
    sf::Color c = sf::Color::Black;
};
typedef std::function<ParStruct(unsigned char)> ParFunc;
typedef std::vector<ParStruct> ParVec;

class Params {
    ParFunc PF;
public:
    Params(std::string);
    Params(ParFunc pf) { PF = pf; };
    ParStruct operator()(unsigned char ix) { return PF(ix); };

    static unsigned int DEPTH, TAIL;
    static double DT, DECAY;
    static ParFunc ArrayParams(const std::vector<ParStruct>&);
    static ParFunc RandomParams(unsigned int, bool, double, double = 200, sf::Color = sf::Color::Black);
    static ParFunc FourierParams(const std::vector<std::complex<double>>&);
};

Params::Params(std::string fname) {
    std::ifstream f(fname);
    if (!f.is_open()) {
        std::cerr << "Could not load params file " << fname << std::endl; exit(0);
    }

    std::string ln, wrd;
    std::getline(f, ln);
    std::istringstream iss(ln);
    //iss >> Params::DT; in future
    iss >> Params::TAIL;
    iss >> Params::DECAY;

    std::getline(f, ln);
    if (ln == "ArrayParams") {

        std::vector<ParStruct> par;
        while (true) {
            std::getline(f, ln);
            if (f.eof()) break;

            iss = std::istringstream(ln);
            double rr, aa, ff;
            unsigned int cr, cg, cb;
            iss >> rr >> aa >> ff >> cr >> cg >> cb;
            par.emplace_back(ParStruct{.r=rr, .a=aa, .f=ff, .c=sf::Color(cr, cg, cb)});
        }
        PF = Params::ArrayParams(par);

    } else if (ln == "RandomParams") {

        std::getline(f, ln);
        iss = std::istringstream(ln);
        unsigned int dp; iss >> dp;
        bool dc = (iss >> wrd, wrd == "D");
        double maxf, maxr;
        iss >> maxf;
        if (!(iss >> maxr)) { PF = Params::RandomParams(dp, dc, maxf); return; }

        unsigned char cr, cg, cb;
        if (!(iss >> cr >> cg >> cb)) PF = Params::RandomParams(dp, dc, maxf, maxr);
        else PF = Params::RandomParams(dp, dc, maxf, maxr, sf::Color(cr, cg, cb));

    } else if (ln == "FourierParams") {

        std::vector<std::complex<double>> c;
        while (true) {
            std::getline(f, ln);
            if (f.eof()) break;

            iss = std::istringstream(ln);
            double xx, yy;
            iss >> xx >> yy;
            c.emplace_back(std::complex<double>(xx, yy));
        }
        PF = Params::FourierParams(c);

    } else {
        std::cerr << "Invalid ptype " << ln << std::endl; exit(0);
    }
}

unsigned int Params::DEPTH = 1, Params::TAIL = 256;
double Params::DT = 0.01, Params::DECAY = 1.0;

ParFunc Params::ArrayParams(const ParVec& par) {
    Params::DEPTH = par.size();
    return [=](unsigned char ix) { return par[par.size() - 1 - ix]; };
}

ParFunc Params::RandomParams(unsigned int n, bool discrete, double maxf, double maxr, sf::Color c) {
    Params::DEPTH = n;
    return [=](unsigned char ix) {
        double f = rand() / (RAND_MAX + 1.0);
        return ParStruct{
            .r = maxr * (rand() / (RAND_MAX + 1.0)),
            .a = 2 * PI * (rand() / (RAND_MAX + 1.0)),
            .f = discrete ? std::round(maxf * f) : maxf * f,
            .c = (c == sf::Color::Black) ? random_hue() : c
        };
    };
}

ParFunc Params::FourierParams(const std::vector<std::complex<double>>& input) {
    // to do: normalize coords
    const int N = input.size();
    const std::complex<double> norm(0, -2.0 * PI / N);
    std::complex<double> output;
    ParVec par;
    par.assign(N, ParStruct{});
    for (int k = 0; k < N; ++k) {
        output = 0;
        for (int n = 0; n < N; n++)
            output += input[n] * exp(norm * (double)k * (double)n);
        par[k] = ParStruct {
            .r = abs(output) / 500,  // arb stuff should go in config
            .a = arg(output),
            .f = (k > N / 2.0) ? k - N : (double)k,
            .c = sf::Color(0, 0, 128)
        };
    }
    return ArrayParams(par);
}

sf::Color random_hue() {
    int rgb[] = {0, 255, 256 * rand() / (int)(RAND_MAX + 1.0)}, order = rand() % 3, r, g, b;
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
