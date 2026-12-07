{ DelfTabulate(Dist) in AoC2026_2_2.delf: made by delfc, not by hand, and remade when the text it's made from changes (hash e0205c880a858b6a) }
const StepsTo: array[TColour] of array[TColour] of Integer = (
  (6, 1, 2, 3, 4, 5),
  (5, 6, 1, 2, 3, 4),
  (4, 5, 6, 1, 2, 3),
  (3, 4, 5, 6, 1, 2),
  (2, 3, 4, 5, 6, 1),
  (1, 2, 3, 4, 5, 6));
