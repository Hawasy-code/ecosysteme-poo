#pragma once
#include <vector>
#include <string>
using namespace std;

const int LARGEUR          = 10;
const int HAUTEUR          = 7;
const int DUREE_VIE_MOUTON = 50;
const int DUREE_VIE_LOUP   = 60;
const int FAIM_MOUTON      = 5;
const int FAIM_LOUP        = 10;

class Entite {
private:
    int x, y;
public:
    Entite(int x, int y);
    virtual ~Entite() {}
    int  getX() const { return x; }
    int  getY() const { return y; }
    void setX(int nx) { x = nx; }
    void setY(int ny) { y = ny; }
    virtual char symbole() const = 0;
};

class SelsMinéraux : public Entite {
public:
    SelsMinéraux(int x, int y);
    char symbole() const override;
};

class Herbe : public Entite {
public:
    Herbe(int x, int y);
    char symbole() const override;
};

class Animal : public Entite {
private:
    int  age;
    int  toursSansManger;
    char sexe;
    bool vivant;
    bool immobile;
public:
    Animal(int x, int y);
    virtual ~Animal() {}
    int  getAge()             const { return age; }
    int  getToursSansManger() const { return toursSansManger; }
    char getSexe()            const { return sexe; }
    bool isVivant()           const { return vivant; }
    bool isImmobile()         const { return immobile; }
    void setVivant(bool v)          { vivant   = v; }
    void setImmobile(bool im)       { immobile = im; }
    void incrementAge()             { age++; }
    void incrementFaim()            { toursSansManger++; }
    void resetFaim()                { toursSansManger = 0; }
    virtual int dureeVieMax() const = 0;
    virtual int faimMax()     const = 0;
    bool doitMourir()         const;
};

class Mouton : public Animal {
public:
    Mouton(int x, int y);
    char symbole() const override;
    int  dureeVieMax() const override;
    int  faimMax()     const override;
};

class Loup : public Animal {
public:
    Loup(int x, int y);
    char symbole() const override;
    int  dureeVieMax() const override;
    int  faimMax()     const override;
};

class Univers {
private:
    int largeur, hauteur, tour;
    vector<Herbe*>        herbes;
    vector<SelsMinéraux*> sels;
    vector<Mouton*>       moutons;
    vector<Loup*>         loups;

    bool valide(int x, int y)                      const;
    bool caseLibreAnimal(int x, int y)             const;
    bool aHerbe(int x, int y)                      const;
    bool aSels(int x, int y)                       const;
    void retirerHerbe(int x, int y);
    void ajouterSels(int x, int y);
    int  nbVivants(bool mouton)                    const;
    pair<int,int> caseAdjacente(int x, int y)      const;
    pair<int,int> caseAdjacenteLibre(int x, int y) const;
    int  moutonAdjacentA(int lx, int ly)           const;

public:
    Univers(int l, int h, int nbMoutons, int nbLoups);
    ~Univers();
    bool mort()    const;
    void afficher() const;
    void etape();
    void simuler(int nbTours);
};