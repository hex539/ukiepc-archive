VIEWER=${@:-column -t}

{
  printf "Category\tProblem\tValidators\tTests\tCorrect\tSubmissions\tShortest(lines)\tShortest(bytes)\n"
  for i in {problems,reserves,practice}/*/
    do
      printf '%s\t' "$(dirname "$i")"
      printf '%s\t' "$(basename "$i")"
      ls $i/input_validators 2>/dev/null | wc -l | tr '\n' '\t'
      ls $i/data/*/*.in 2>/dev/null | wc -l | tr '\n' '\t'
      ls $i/submissions/accepted/*.* 2>/dev/null | wc -l | tr '\n' '\t'
      ls $i/submissions/*/*.* 2>/dev/null | wc -l | tr '\n' '\t'
      wc -l $i/submissions/accepted/*.* 2>/dev/null | awk '{print $1}' | sort -g | head -n1 | tr '\n' '\t'
      wc -c $i/submissions/accepted/*.* 2>/dev/null | awk '{print $1}' | sort -g | head -n1 | tr '\n' '\t'
      echo
     done
} | $VIEWER
