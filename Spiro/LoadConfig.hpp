#ifndef SPIRO_LOADCONF_HPP
#define SPIRO_LOADCONF_HPP

#include "Config.hpp"

namespace Spiro {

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

}

#endif
