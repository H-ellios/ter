# Résumé article High-Performance By-Example Noise using a Histogram-Preserving Blending Operator

- La nouvelle méthode se base sur la méhode du bruit Texton mais en réduisant le nombre de texture fetch de 30 à 3 , accélérant les calculs de 20 fois 
- La méthode se base sur le tiling and blending 
- Afin de traiter les cas des histogrammes non-gaussiens , une "gaussianisation" est faite comme pour l'article du tiling and blending , on fait en sorte que l'histogramme match un histogramme cible
- Une première approche consiste à faire du blending linéaire cependant cette méthode réduit la variance , ne conserve pas la variance , et crée de nouvelles couleurs. Une autre approche est de faire de la préservation de variance mais cela est accompagné parfois de ghosting ou de mauvaises couleurs
- Afin de pallier à ce problème , les auteurs rendent les variables aléatoires gaussiennes et après calcul appliquent un histogramme inversé pour récupérer l'histogramme de base
- Afin d'appliquer une transformation à l'histogramme , on va d'abord générer une image à l'aide de l'inverse de la CDF (cumulative density function) puis minimiser les erreurs entre le résultat et l'image de base  afin d'obtenir une bijection entre les nouveaux pixels et les anciens pixels et utiliser une look up table pour faire la transformation inverse
- Au final cette méthode ne demande que 3 hash randoms ,3 évaluations de poids et 4 textures fetch , cependant cette méthode ne reproduit pas forcément bien toutes les structures 