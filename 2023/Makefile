.PHONY: all clean statements images check

all: \
    statements

IMAGES := problems/clearing/problem_statement/sample1.pdf \
    problems/glaciertravel/problem_statement/sample2.pdf \
    problems/minitetris/problem_statement/sample1.pdf

images: $(IMAGES)

clean:
	rm -f *.aux *.log *.toc statements.pdf $(IMAGES)
	rm -rf ./packages

statements: images
	lualatex statements.tex && \
	lualatex statements.tex

check:
	./scripts/check_problem.sh

problems/clearing/problem_statement/sample1.pdf:
	asy -o - -f pdf problems/clearing/problem_statement/visualize.asy < problems/clearing/data/sample/1.in > problems/clearing/problem_statement/sample1.pdf
problems/glaciertravel/problem_statement/sample2.pdf:
	asy -o - -f pdf problems/glaciertravel/problem_statement/visualize.asy < problems/glaciertravel/data/sample/2.in > problems/glaciertravel/problem_statement/sample2.pdf
problems/minitetris/problem_statement/sample1.pdf:
	asy -f pdf -o problems/minitetris/problem_statement/sample1.pdf problems/minitetris/problem_statement/sample1.asy
