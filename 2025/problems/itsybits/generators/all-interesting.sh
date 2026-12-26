tcn=1
for i in {2,7,13,16,31,32,33,59}
  do
    tcs=$(printf '%02d' $tcn)
    inp=$(bc <<< "2^$i - 1")
    echo "$inp" > "data/secret/${tcs}.in"
    ./submissions/accepted/rgl.py < "data/secret/${tcs}.in" > "data/secret/${tcs}.ans"
    ((++tcn))

    tcs=$(printf '%02d' $tcn)
    inp=$(bc <<< "2^$i")
    echo "$inp" > "data/secret/${tcs}.in"
    ./submissions/accepted/rgl.py < "data/secret/${tcs}.in" > "data/secret/${tcs}.ans"
    ((++tcn))

    tcs=$(printf '%02d' $tcn)
    inp=$(bc <<< "2^$i + 1")
    echo "$inp" > "data/secret/${tcs}.in"
    ./submissions/accepted/rgl.py < "data/secret/${tcs}.in" > "data/secret/${tcs}.ans"
    ((++tcn))


  done
