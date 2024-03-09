# Résumé

-   Amélioration de l'algorithme de Neyret et Heitz qui prend plusieurs minutes pour une texture 256*256 avec une lookup table 3D
-   Histogramme uniquement sur la luminance
-   Plusieurs simplifications : textures en 8-bit , nuances de gris , lookup table 1D , histogramme sur 1 canal au lieu de 3
-   Plusieurs contraintes : 4096*4096 et calculs en 1 fraction de seconde
-   Sources de clipping avec la méthode de Heitz 
-   Afin d'éviter une des sources du clipping lié à la distribution gaussienne infini , passage à la distribution gaussienne tronquée
-   Passage de rgb à YCbCr afin de faire un histogramme sur la luminance uniquement et éviter les artéfacts de couleurs mais à utiliser uniquement si nécessaire
-   Possibilité d'utiliser la distribution uniforme à la place de la distribution gaussienne tronquée