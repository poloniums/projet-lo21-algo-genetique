initIndivIter (longueur_individu : Entier) : Liste
    i : Entier 
    tête : Liste
    nouveau : Liste
    Début
    Si longueur_individu <= 0 Alors
        renvoyer Vide
    FinSi
    tête<-Vide
    Pour i <-1 à longueur_individu
        nouveau<-Allouer(Noeud_Bit)
        nouveau.bit <- ValeurAleatoire(0,1)
        nouveau.suivant <- tête
        tête <- nouveau
    FinPour
    Renvoyer tête
Fin

initIndivRec (longueur_individu : Entier) : Liste
    nouveau : Liste
    Début 
    Si longueur_individu <= 0 Alors
        renvoyer Vide
    Sinon
        nouveau<-Allouer(Noeud_Bit)
        nouveau.bit<-ValeurAleatoire(0,1)
        nouveau.suivant<-(initIndivRec(longueur_individu-1))
        renvoie nouveau
    FinSi
    Fin

libererIndiv (individu : Liste)
    courant : Liste
    Début 
        TantQue individu != Vide Faire
            courant <- individu
            individu <- individu.suivant 
            libérer(courant)
        FinTantQue
    Fin

copierIndiv (Individu : Liste) : Liste
Nouveau : Liste 
Début 
Si Liste EstVide(Individu) Alors 
    Renvoyer Vide 
Sinon 
    Allouer(Nouveau)
    Nouveau.bit<-Individu.bit
    Nouveau.suivant<-copierIndiv(Individu.suivant)
    Renvoyer Nouveau
FinSi
Fin

decoderIndiv (Individu : Liste) : Entier
i : Entier
resultat : Entier
Début 
    resultat <- 0
    i <- 0
    TantQue !EstVide(Individu) Faire
        Si Individu.bit = 1 Alors
            resultat <- resultat + 2^i
        FinSi 
        i<-i+1
        Individu <- Individu.suivant
    FinTantQue
    Retourner resultat
Fin

qualiteIndivF1(Individu : Liste, longIndiv : Entier, double A, double B) : Réel
Y : Entier
X : Réel
resultat : Réel
Début
    Y <- decoderIndiv(Individu)
    X <- (Y/(2^longIndiv)*(B-A))+A
    resultat <- -(X^2)
    Renvoyer resultat
Fin

croiserIndiv(Individu1 : Liste, Individu2 : Liste ,pCroise : Réel)
aléatoire : Réel
tempBit : Entier
tete1 : Liste
tete2 : Liste
Début
    tete1 <- Individu1
    tete2 <- Individu2
    TantQue !EstVide(Individu1) et !EstVide(Individu2) Faire
        aléatoire <- ValeurAleatoireReel(0,1)
        Si aléatoire < pCroise Alors
            tempBit <- Individu1.bit
            Individu1.bit <- Individu2.bit
            Individu2.bit <- tempBit
        FinSi
            Individu1 <- Individu1.suivant
            Individu2 <- Individu2.suivant
    FinTantQue
Fin

qualiteIndivF2(Individu : Liste, longIndiv : Entier, double A, double B) : Réel
Y : Entier
X : Réel
resultat : Réel
Début
    Y <- decoderIndiv(Individu)
    X <- (Y/(2^longIndiv)*(B-A))+A
    resultat <- -ln(X)
    Renvoyer resultat
Fin
