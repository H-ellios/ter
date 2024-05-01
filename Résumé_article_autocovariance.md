# Résumé article autocovariance 

- La texture de synthèse est un domaine déjà largement étudié cependant l'ajout de contraintes rend le tout bien plus complexe ce qui fait que la plupart des méthodes déjà mise en place ne satisfont pas les nouvelles contraintes.
- Pour pallier à ça, les chercheurs d'ICube ont mis en place une nouvelle méthode afin d'améliorer la synthèse de textures en préservant l'autocovariance. Cette méthode est basé sur l'algorithme de Tiling and Blending de Heitz et Neyret.
- Afin d'améliorer cette algorithme plusieurs pistes ont été trouvés. Un sampler d'importance a été utilisé afin d'améliorer le tiling apériodique en préservant l'autocovariance. L'utilisation d'un sampler uniforme était problématique car cela rendait plus difficile de conserver l'autocovariance.
- Cependant plusieurs problèmes découlent de la préservartion de l'autocovariance car le calcul optimal revient à faire un tiling périodique et que le calcul même va à l'encontre du calcul parallèle que l'on veut faire.
- Afin de partiellement conserver l'autocovariance , la corrélation négative est écarté du calcul et pour éviter des problémes de dimensions, toutes les dimensions du calcul de l'autocovariance sont fusionnés en une.
- Un algorithme de tiling and blending dérivé a été fait se basant sur l'algorithme de Heitz et Neyret qui réduit le nombre d'accés texture à deux mais qui augmente les potentiels répétitions de la texture.
- Grâce à tout ceci , une nouvelle méthode a été développé permettant de préserver l'autocovariance sur les tuiles de textures ainsi que d'éviter des textures trop aléatoires. Cependant cette algorithme n'est fonctionnel qu'avec un exemplar periodique et dans certains cas ne donne pas une apparence satisfaisante

