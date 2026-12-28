set encoding utf8
set terminal pngcairo size 900,900
set output "maillage.png"

set title "Maillage triangulaire du carré unité"
set xlabel "x"
set ylabel "y"
set size ratio -1
set xrange [-0.03:1.03]
set yrange [-0.03:1.03]
unset key

plot "maillage_triangles.dat" using 1:2 with lines lc rgb "#6486A3" lw 1, \
     "maillage_bord.dat" using 1:2 with lines lc rgb "#172B3A" lw 2