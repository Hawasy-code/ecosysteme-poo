#include "ecosysteme.h"
#include <iostream>
#include <cstdlib>
using namespace std;

// ============================================================
Entite::Entite(int x, int y) : x(x), y(y) {}

SelsMinéraux::SelsMinéraux(int x, int y) : Entite(x, y) {}
char SelsMinéraux::symbole() const { return 'S'; }

Herbe::Herbe(int x, int y) : Entite(x, y) {}
char Herbe::symbole() const { return 'H'; }

// ============================================================
Animal::Animal(int x, int y)
    : Entite(x, y), age(0), toursSansManger(0),
      sexe(rand() % 2 == 0 ? 'M' : 'F'), vivant(true), immobile(false) {}

bool Animal::doitMourir() const {
    return age >= dureeVieMax() || toursSansManger > faimMax();
}

// ============================================================
Mouton::Mouton(int x, int y) : Animal(x, y) {}
char Mouton::symbole()      const { return 'M'; }
int  Mouton::dureeVieMax()  const { return DUREE_VIE_MOUTON; }
int  Mouton::faimMax()      const { return FAIM_MOUTON; }

Loup::Loup(int x, int y) : Animal(x, y) {}
char Loup::symbole()      const { return 'L'; }
int  Loup::dureeVieMax()  const { return DUREE_VIE_LOUP; }
int  Loup::faimMax()      const { return FAIM_LOUP; }

// ============================================================
bool Univers::valide(int x, int y) const {
    return x >= 0 && x < largeur && y >= 0 && y < hauteur;
}

bool Univers::caseLibreAnimal(int x, int y) const {
    for(auto m : moutons) if(m->isVivant() && m->getX()==x && m->getY()==y) return false;
    for(auto l : loups)   if(l->isVivant() && l->getX()==x && l->getY()==y) return false;
    return true;
}

bool Univers::aHerbe(int x, int y) const {
    for(auto h : herbes) if(h->getX()==x && h->getY()==y) return true;
    return false;
}

bool Univers::aSels(int x, int y) const {
    for(auto s : sels) if(s->getX()==x && s->getY()==y) return true;
    return false;
}

void Univers::retirerHerbe(int x, int y) {
    for(int i = 0; i < (int)herbes.size(); i++) {
        if(herbes[i]->getX()==x && herbes[i]->getY()==y) {
            delete herbes[i];
            herbes.erase(herbes.begin() + i);
            return;
        }
    }
}

void Univers::ajouterSels(int x, int y) {
    if(!aSels(x, y)) sels.push_back(new SelsMinéraux(x, y));
}

int Univers::nbVivants(bool mouton) const {
    int n = 0;
    if(mouton) { for(auto m : moutons) if(m->isVivant()) n++; }
    else       { for(auto l : loups)   if(l->isVivant()) n++; }
    return n;
}

pair<int,int> Univers::caseAdjacente(int x, int y) const {
    vector<pair<int,int>> v;
    for(int dx=-1; dx<=1; dx++)
        for(int dy=-1; dy<=1; dy++) {
            if(dx==0 && dy==0) continue;
            int nx=x+dx, ny=y+dy;
            if(valide(nx,ny)) v.push_back({nx,ny});
        }
    return v[rand() % v.size()];
}

pair<int,int> Univers::caseAdjacenteLibre(int x, int y) const {
    vector<pair<int,int>> v;
    for(int dx=-1; dx<=1; dx++)
        for(int dy=-1; dy<=1; dy++) {
            if(dx==0 && dy==0) continue;
            int nx=x+dx, ny=y+dy;
            if(valide(nx,ny) && caseLibreAnimal(nx,ny)) v.push_back({nx,ny});
        }
    if(v.empty()) return {-1,-1};
    return v[rand() % v.size()];
}

int Univers::moutonAdjacentA(int lx, int ly) const {
    for(int i=0; i<(int)moutons.size(); i++) {
        auto m = moutons[i];
        if(!m->isVivant()) continue;
        if(abs(m->getX()-lx)<=1 && abs(m->getY()-ly)<=1) return i;
    }
    return -1;
}

// ============================================================
Univers::Univers(int l, int h, int nbMoutons, int nbLoups)
    : largeur(l), hauteur(h), tour(0) {
    for(int x=0; x<largeur; x++)
        for(int y=0; y<hauteur; y++)
            herbes.push_back(new Herbe(x,y));
    int places=0;
    while(places < nbMoutons) {
        int x=rand()%largeur, y=rand()%hauteur;
        if(caseLibreAnimal(x,y)) { moutons.push_back(new Mouton(x,y)); places++; }
    }
    places=0;
    while(places < nbLoups) {
        int x=rand()%largeur, y=rand()%hauteur;
        if(caseLibreAnimal(x,y)) { loups.push_back(new Loup(x,y)); places++; }
    }
}

Univers::~Univers() {
    for(auto h : herbes)  delete h;
    for(auto s : sels)    delete s;
    for(auto m : moutons) delete m;
    for(auto l : loups)   delete l;
}

bool Univers::mort() const {
    for(auto m : moutons) if(m->isVivant()) return false;
    for(auto l : loups)   if(l->isVivant()) return false;
    return true;
}

void Univers::afficher() const {
    cout << "\n  ";
    for(int x=1; x<=largeur; x++) cout << " " << x << "  ";
    cout << "\n";
    for(int y=0; y<hauteur; y++) {
        cout << (char)('A'+y) << " ";
        for(int x=0; x<largeur; x++) {
            char c=' ';
            bool aL=false, aM=false;
            for(auto l : loups)   if(l->isVivant() && l->getX()==x && l->getY()==y) { aL=true; break; }
            for(auto m : moutons) if(m->isVivant() && m->getX()==x && m->getY()==y) { aM=true; break; }
            if(aL)            c='L';
            else if(aM)       c='M';
            else if(aHerbe(x,y)) c='H';
            else if(aSels(x,y))  c='S';
            cout << "[" << c << "] ";
        }
        cout << "\n  +";
        for(int x=0; x<largeur; x++) cout << "---+";
        cout << "\n";
    }
    cout << "Tour " << tour
         << " | Loups : "   << nbVivants(false)
         << " | Moutons : " << nbVivants(true) << "\n";
}

void Univers::etape() {
    tour++;
    vector<string> events;
    vector<Mouton*> nouveauxMoutons;
    vector<Loup*>   nouveauxLoups;

    for(auto m : moutons) {
        if(!m->isVivant()) continue;
        m->incrementAge();
        m->incrementFaim();
        if(m->isImmobile()) { m->setImmobile(false); continue; }

        auto [nx,ny] = caseAdjacente(m->getX(), m->getY());
        m->setX(nx); m->setY(ny);

        if(aHerbe(m->getX(), m->getY())) {
            retirerHerbe(m->getX(), m->getY());
            m->resetFaim();
        }

        if(m->doitMourir()) {
            m->setVivant(false);
            ajouterSels(m->getX(), m->getY());
            events.push_back(m->getAge() >= DUREE_VIE_MOUTON
                ? "Un mouton meurt de vieillesse."
                : "Un mouton meurt de faim.");
            continue;
        }

        for(auto m2 : moutons) {
            if(!m2->isVivant() || m2==m || m->getSexe()==m2->getSexe()) continue;
            if(abs(m->getX()-m2->getX())<=1 && abs(m->getY()-m2->getY())<=1) {
                auto [bx,by] = caseAdjacenteLibre(m->getX(), m->getY());
                if(bx != -1) {
                    nouveauxMoutons.push_back(new Mouton(bx,by));
                    m->setImmobile(true);
                    m2->setImmobile(true);
                    events.push_back("Un mouton est né !");
                }
                break;
            }
        }
    }
    for(auto m : nouveauxMoutons) moutons.push_back(m);

    for(auto l : loups) {
        if(!l->isVivant()) continue;
        l->incrementAge();
        l->incrementFaim();
        if(l->isImmobile()) { l->setImmobile(false); continue; }

        auto [nx,ny] = caseAdjacente(l->getX(), l->getY());
        l->setX(nx); l->setY(ny);

        int idx = moutonAdjacentA(l->getX(), l->getY());
        if(idx != -1) {
            ajouterSels(moutons[idx]->getX(), moutons[idx]->getY());
            moutons[idx]->setVivant(false);
            l->resetFaim();
            events.push_back("Un loup a mangé un mouton.");
        }

        if(l->doitMourir()) {
            l->setVivant(false);
            ajouterSels(l->getX(), l->getY());
            events.push_back(l->getAge() >= DUREE_VIE_LOUP
                ? "Un loup meurt de vieillesse."
                : "Un loup meurt de faim.");
            continue;
        }

        for(auto l2 : loups) {
            if(!l2->isVivant() || l2==l || l->getSexe()==l2->getSexe()) continue;
            if(abs(l->getX()-l2->getX())<=1 && abs(l->getY()-l2->getY())<=1) {
                auto [bx,by] = caseAdjacenteLibre(l->getX(), l->getY());
                if(bx != -1) {
                    nouveauxLoups.push_back(new Loup(bx,by));
                    l->setImmobile(true);
                    l2->setImmobile(true);
                    events.push_back("Un loup est né !");
                }
                break;
            }
        }
    }
    for(auto l : nouveauxLoups) loups.push_back(l);

    vector<SelsMinéraux*> selsRestants;
    for(auto s : sels) {
        if(!aHerbe(s->getX(), s->getY())) {
            herbes.push_back(new Herbe(s->getX(), s->getY()));
            events.push_back("De l'herbe repousse !");
            delete s;
        } else {
            selsRestants.push_back(s);
        }
    }
    sels = selsRestants;

    for(auto& e : events) cout << "  >> " << e << "\n";
}

void Univers::simuler(int nbTours) {
    afficher();
    for(int i=0; i<nbTours && !mort(); i++) {
        cout << "\n--- Tour " << (tour+1) << " ---\n";
        etape();
        afficher();
    }
    if(mort())
        cout << "\n*** L'univers est mort apres " << tour << " tours. ***\n";
    else
        cout << "\n*** Simulation terminee apres " << tour << " tours. ***\n";
}