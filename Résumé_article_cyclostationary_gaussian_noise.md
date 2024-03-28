# Résumé article cyclostationary gaussian noise

- Plusieurs classes de processus stochastique non-stationaire mais le papier se concentre sur la classe des processus stochastique cyclostationnaires (généralisation du modèle 1D) (generateurs de bruits procéduraux)
- C'est un procédé qui est caractérisé par la péridicité de ses statistiques qui n'a pas encore était utilisé dans le domaine des graphismes et de la synthèse de bruit procédural
- On suppose que tous les processus sont cycloergodique (Les propriétés peuvent être estimées sur une seule réalisation)
- L'autocovariance est calculé avec la transformée de Fourier de R par respect pour t dans le cas cyclostationnaire
- Une méthode pour créer des tectures de bruit cyclostationnaires est d'adapter les bruits procéduraux déjà existants avec la transformée de Fourier
- Création d'un nouveau model de bruit , le bruit de grenaille discret asymptotique cyclostationnaire (vraiment un nom de classe de Java). Proche d'un type de bruit controllé localement
- Une variante du bruit haute-performance a été faite cyclostationnairement qui fonctionne comme un algorithme de tiling and blending , cepandant ces méhodes de synthèses se font sur des textures avec des statitiques gaussiennes cyclostationnaires
- Pour palier à ce problème , on peut gaussianiser les histogrammes