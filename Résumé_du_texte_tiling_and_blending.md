# Résumé texte Procedural Stochastic Textures by Tiling and Blending by Thomas Deliot and Eric Heitz

- Heitz et Deliot ont découvert une nouvelle méthode de texturages procédural permettant d'utiliser des textures stochastiques telle que des textures naturelles.
- Cette nouvelle méthode se base sur un algorithme de type tiling and blending ainsi que sur une préservation d'histogramme.
- Le principe de cette algorithme est de découper l'espace final en triangles équilatéreaux en utilisant un bruit perlin puis d'appliquer la texture sur les différents sommets.
- Cependant en utilisant cette méthode avec un blending linéaire , on se retrouve avec du flou sur les centres des triangles.
- Afin de palier à ce problème, les chercheurs ont préservé la variance des valeurs avant de faire le blending ce qui permet d'avoir un rendu convenable sur les histogrammes gaussiens.
- Pour gérer les non-gaussiens , tout l'histogramme est préservé. L'histogramme est d'abord précalculé afin d'appliquer une distribution gaussienne pour normaliser l'histogramme.
- Suite à cela on calcule la distribution cumulative et son inverse afin de pouvoir modifier l'histogramme normalisé et rétablir la forme de l'histogramme par rapport à l'histogramme avant modification.