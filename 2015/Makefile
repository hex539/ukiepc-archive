.PHONY: all

all: \
    statements

clean:
	rm -f *.aux
	rm -f *.log
	rm -f *.toc
	rm -f statements.pdf
	rm -rf ./packages

statements:
	lualatex statements.tex && \
	lualatex statements.tex

solutions: solutions.tex
	xelatex solutions.tex

check:
	./scripts/check_problem.sh


