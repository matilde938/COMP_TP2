{ if-then-else, expressoes booleanas e read }
program Maior;
var a, b : integer;
    ok : boolean;
begin
  read(a, b);
  ok := (a > b) and not (a = 0);
  if ok then
<<<<<<< HEAD
    writeln('a e maior')
  else if a = b then
    writeln('iguais')
  else
    writeln('b e maior');
=======
    writeln('a é maior')
  else if a = b then
    writeln('iguais')
  else
    writeln('b é maior');
>>>>>>> 7a36d8aa746aba9debfd68abc8d787a8934b5637
end.
