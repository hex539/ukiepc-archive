.PHONY: all clean statements images check solutions

all: \
    statements

IMAGES := problems/hedge/problem_statement/sample1.pdf \
    problems/hedge/problem_statement/sample2.pdf \
    problems/hedge/problem_statement/sample3.pdf \
    problems/knitting/problem_statement/sample1.pdf \
    problems/knitting/problem_statement/sample2.pdf \
    problems/knitting/problem_statement/sample3.pdf \
    problems/knitting/problem_statement/sample4.pdf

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

problems/hedge/problem_statement/sample1.pdf:
	cd problems/hedge && ./create-images.sh
problems/hedge/problem_statement/sample2.pdf:
	cd problems/hedge && ./create-images.sh
problems/hedge/problem_statement/sample3.pdf:
	cd problems/hedge && ./create-images.sh
problems/knitting/problem_statement/sample1.pdf:
	cd problems/knitting && ./create-images.sh
problems/knitting/problem_statement/sample2.pdf:
	cd problems/knitting && ./create-images.sh
problems/knitting/problem_statement/sample3.pdf:
	cd problems/knitting && ./create-images.sh
problems/knitting/problem_statement/sample4.pdf:
	cd problems/knitting && ./create-images.sh
