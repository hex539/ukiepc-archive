.PHONY: all clean statements images check solutions

all: \
    statements

IMAGES := problems/ballpark/problem_statement/chart.pdf \
    problems/crookeddealing/problem_statement/sample.pdf \
    problems/grandcentral/problem_statement/sample.pdf \
    problems/jammedgym/problem_statement/fig.pdf \
    problems/loweffortleague/problem_statement/sample2.pdf \
    problems/mosaic/problem_statement/sample.pdf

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

problems/ballpark/problem_statement/chart.pdf:
	asy -f pdf -o problems/ballpark/problem_statement/chart.pdf problems/ballpark/problem_statement/chart.asy
problems/crookeddealing/problem_statement/sample.pdf:
	asy -f pdf -o problems/crookeddealing/problem_statement/sample.pdf problems/crookeddealing/problem_statement/sample.asy
problems/grandcentral/problem_statement/sample.pdf:
	asy -f pdf -o problems/grandcentral/problem_statement/sample.pdf problems/grandcentral/problem_statement/sample.asy
problems/jammedgym/problem_statement/fig.pdf:
	$(MAKE) -C problems/jammedgym/problem_statement fig.pdf
problems/loweffortleague/problem_statement/sample2.pdf:
	cd problems/loweffortleague/problem_statement && lualatex sample2.tex && rm -f sample2.aux sample2.log
problems/mosaic/problem_statement/sample.pdf:
	asy -f pdf -o problems/mosaic/problem_statement/sample.pdf problems/mosaic/problem_statement/sample.asy
