#include <iostream>

#include <fstream>
#include <vector>
#include <string>

struct Stats {
    int up = 0, down = 0, same = 0;
    double maxUp = 0;
    double maxDown = 0;       

    double sumDelta = 0;
    double sumDeltaSq = 0;

    double avgDelta = 0;
    double rms = 0;

    double lastPrice = 0;
    bool hasLast = false;

    int totalPriceChanges = 0; // 1-2 milyar tane tick gelebilir. int ile ifade edilebilir 2^32
};

//extern "C" void update_stats_math(Stats* s, double delta, double newPrice);

double root(double x)
{
    if (!x)
        return 0;

    double xbefore = 0; 
    double xnext = 1000;
    double err = 1;

    while (err > 0.000000000000001) {
        xbefore = xnext;
        xnext = (xbefore * xbefore + x) / (2 * xbefore);

        err = xbefore - xnext;
        if (err < 0)
            err = err * -1;
    }

    return xnext;
}

void update_stats_math(Stats* s, double delta, double newPrice)
{
   s->lastPrice = newPrice;
   s->sumDelta += delta;
   s->sumDeltaSq += delta * delta;
   s->avgDelta = s->sumDelta / s->totalPriceChanges;

   s->rms = root(s->sumDeltaSq / (double)s->totalPriceChanges);
}

//UPDATE STATS
void update_with_tick(Stats& s, double newPrice) {

    s.totalPriceChanges++;

    if (!s.hasLast) {
        s.lastPrice = newPrice;
        s.hasLast = true;
        return;
    }

    double delta = newPrice - s.lastPrice;

    if (delta > 0) s.up++;
    else if (delta < 0) s.down++;
    else s.same++;

    if (delta > s.maxUp) s.maxUp = delta;
    if (delta < s.maxDown) s.maxDown = delta;

    update_stats_math(&s, delta, newPrice);
}

void printStats(Stats& s)
{
    std::cout << "\n-------------------------------\n";
    std::cout << "Toplam fiyat sayisi: " << s.totalPriceChanges << "\n";
    std::cout << "Artis: " << s.up << "  Azalis: " << s.down << "  Ayni: " << s.same << "\n";
    std::cout << "Max artis: " << s.maxUp << "\n";
    std::cout << "Max dusus: " << s.maxDown << "\n";
    std::cout << "Ortalama degisim: " << s.avgDelta << "\n";
    std::cout << "RMS: " << s.rms << "\n";
    std::cout << "-------------------------------\n";
}

int main(int argc, char* argv[]) {
    if (argc != 2) 
        return 1;

    std::ifstream file(argv[1]);
    if (!file.is_open())
        return 1;

    std::vector<float> prices;
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        prices.push_back(std::stof(line));
    }
    file.close();

    Stats s;
    for (double price : prices)
        update_with_tick(s, price);
   
    printStats(s);
    return 0;
}
