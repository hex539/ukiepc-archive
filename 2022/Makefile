.PHONY: all clean statements images check

all: \
    statements

IMAGES := problems/alpine/problem_statement/visualize.pdf

images: $(IMAGES)

clean:
	rm -f *.aux *.log *.toc statements.pdf $(IMAGES)
	rm -rf ./packages

statements: images
	lualatex statements.tex && \
	lualatex statements.tex

check:
	./scripts/check_problem.sh

problems/alpine/problem_statement/visualize.pdf:
	asy -o - -f pdf problems/alpine/problem_statement/visualize.asy < problems/alpine/data/sample/1.in > problems/alpine/problem_statement/visualize.pdf
