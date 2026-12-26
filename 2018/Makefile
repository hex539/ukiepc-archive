.PHONY: all clean statements images check solutions

all: \
    statements

IMAGES := problems/bus/problem_statement/fig.pdf \
    problems/dynamo/problem_statement/fig.pdf \
    problems/gardenvampire/problem_statement/sample2.pdf \
    problems/kings/problem_statement/sample2.pdf

images: $(IMAGES)

clean:
	rm -f *.aux *.log *.toc statements.pdf $(IMAGES)
	rm -rf ./packages

statements: images
	lualatex statements.tex && \
	lualatex statements.tex

solutions: solutions.tex
	xelatex solutions.tex

check:
	./scripts/check_problem.sh

problems/bus/problem_statement/fig.pdf:
	$(MAKE) -C problems/bus/problem_statement fig.pdf
problems/dynamo/problem_statement/fig.pdf:
	$(MAKE) -C problems/dynamo/problem_statement fig.pdf
problems/gardenvampire/problem_statement/sample2.pdf:
	asy -f pdf -o problems/gardenvampire/problem_statement/sample2.pdf problems/gardenvampire/problem_statement/sample2.asy
problems/kings/problem_statement/sample2.pdf:
	cd problems/kings/problem_statement && lualatex sample2.tex && rm -f sample2.aux sample2.log
