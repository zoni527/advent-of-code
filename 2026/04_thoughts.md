# Examples
```
rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???
```

## rgbrgbrgb
- no unkowns
- three unique characters
- repeating substring pattern of three characters

## ?rv
- one unkown
- two unique characters
- unkown at the edge of the string allows for repetition
  to satisfy the condition
    - rv * 2 -> rvrv, choose vrv -> symmetric -> substring found
- symmetry is key?

## o??v???y
- five uknowns
- three unique characters
- symmetry not immediately obvious
- two unknowns between known characters
- how to arrive at ovyvo?
- how to know that the length is five?
- Monte Carlo?

## ??bg?v??
- five unknowns
- three unique
- one unknown between known set of uniques
- trim unknowns from left and right, extend found pattern

## ??b?????
- one known
- number of unknows doesn't matter
- one instruction is enough

## ???
- all unkown
- one instruction is enough

## General (I think I got it)
- repeating pattern -> starting letter doesn't matter, rotating the pattern
would always produce the same result (moving letters from either end to the
other)
- periods with different sizes, indices of remaining characters fit into period
using modulo
- possible periods vary from the amount of unique characters to the length of
the whole sequence
- if all known characters' indices in the window fit that window is valid
    - a character can fit on top of itself or on top of an unknown
