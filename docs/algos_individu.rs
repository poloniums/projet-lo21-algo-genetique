initIndivIter (longueur_individu : Entier) : Liste
    i : Entier 
    tête : Liste
    nouveau : Liste
    Début
    Si longueur_individu <= 0 Alors
        renvoyer nil
    FinSi
    tête<-nil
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
        renvoyer nil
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
        TantQue individu != nil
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
    Nouveau.valeur<-Individu.valeur
    Nouveau.suivant<-copierIndiv(Individu.suivant)
    Renvoyer Nouveau
FinSi
Fin

decoderIndiv (Individu : Liste) : Liste
i : Entier
resultat : Entier
Début 
    i <- 0
    TantQue !EstVide(Individu) Alors
        resultat += 2**i 
        i=i+1
    FinTantQue
    Retourner resultat
Fin