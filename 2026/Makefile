.PHONY: all clean statements images check solutions

all: \
    statements

IMAGES := problems/austere/problem_statement/sample1.pdf \
    problems/bustblasting/problem_statement/bust.pdf \
    problems/dire/problem_statement/sample1.pdf \
    problems/gloucester/problem_statement/sample1.pdf \
    problems/hoptimization/problem_statement/sample1.pdf \
    problems/jammer/problem_statement/sample3.pdf \
    problems/kiltpaint/problem_statement/sample1.pdf \
    problems/kiltpaint/problem_statement/sample2.pdf \
    problems/lawnstripes/problem_statement/sample1.pdf \
    problems/midclocking/problem_statement/sample2.pdf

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

problems/austere/problem_statement/sample1.pdf:
	asy -f pdf -o problems/austere/problem_statement/sample1.pdf problems/austere/problem_statement/sample1.asy
problems/bustblasting/problem_statement/bust.pdf:
	asy -f pdf -o problems/bustblasting/problem_statement/bust.pdf problems/bustblasting/problem_statement/bust.asy
problems/dire/problem_statement/sample1.pdf:
	asy -f pdf -o problems/dire/problem_statement/sample1.pdf problems/dire/problem_statement/sample1.asy
problems/gloucester/problem_statement/sample1.pdf:
	asy -f pdf -o problems/gloucester/problem_statement/sample1.pdf problems/gloucester/problem_statement/sample1.asy
problems/hoptimization/problem_statement/sample1.pdf:
	asy -f pdf -o problems/hoptimization/problem_statement/sample1.pdf problems/hoptimization/problem_statement/sample1.asy
problems/jammer/problem_statement/sample3.pdf:
	asy -f pdf -o problems/jammer/problem_statement/sample3.pdf problems/jammer/problem_statement/sample3.asy
problems/kiltpaint/problem_statement/sample1.pdf:
	asy -f pdf -o problems/kiltpaint/problem_statement/sample1.pdf problems/kiltpaint/problem_statement/sample1.asy
problems/kiltpaint/problem_statement/sample2.pdf:
	asy -f pdf -o problems/kiltpaint/problem_statement/sample2.pdf problems/kiltpaint/problem_statement/sample2.asy
problems/lawnstripes/problem_statement/sample1.pdf:
	asy -f pdf -o problems/lawnstripes/problem_statement/sample1.pdf problems/lawnstripes/problem_statement/sample1.asy
problems/midclocking/problem_statement/sample2.pdf:
	asy -f pdf -o problems/midclocking/problem_statement/sample2.pdf problems/midclocking/problem_statement/sample2.asy
