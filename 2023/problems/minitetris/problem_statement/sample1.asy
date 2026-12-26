defaultpen(0.05);

path block = (0,0) -- (0,1) -- (1,1) -- (1,0) -- cycle;
path[] square = {block, shift(0,1)*block, shift(1,0)*block, shift(1,1)*block};
path[] zed = {shift(0,1)*block, shift(1,1)*block, shift(1,0)*block, shift(2,0)*block};
path[] el = {shift(0,1)*block, shift(0,0)*block, shift(1,0)*block};
path[] le = {shift(-1,1)*block, shift(0,0)*block, shift(0,1)*block};

filldraw(shift(-3,0)*square, fillpen=purple);
filldraw(shift(-1,0)*el, fillpen=green);
filldraw(shift( 0,0)*zed, fillpen=red);
filldraw(shift(+2,0)*zed, fillpen=grey);
filldraw(shift(+5,0)*le, fillpen=blue);
filldraw(shift(+6,0)*square, fillpen=red);

shipout(bbox(xmargin=0.1, ymargin=0.1, white, Fill));
