set encoding utf8
set terminal pngcairo size 900,900
set output "solution.png"

set title "Température aux nœuds du maillage"
set xlabel "x"
set ylabel "y"
set cblabel "Température"
set size ratio -1
set xrange [-0.03:1.03]
set yrange [-0.03:1.03]
set palette defined (0 "blue", 0.5 "yellow", 1 "red")
unset key

plot "solution.dat" using 1:2:3 with points pt 7 ps 0.8 lc palette