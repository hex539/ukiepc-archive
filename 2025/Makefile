.PHONY: all clean statements images check solutions

all: \
    statements

IMAGES := problems/arboreal/problem_statement/sample1.pdf \
    problems/arboreal/problem_statement/sample2.pdf \
    problems/arboreal/problem_statement/sample3.pdf \
    problems/arboreal/problem_statement/sample4.pdf \
    problems/bricks/problem_statement/sample1.pdf \
    problems/bricks/problem_statement/sample2.pdf \
    problems/bricks/problem_statement/sample3.pdf \
    problems/klaus/problem_statement/sample1.pdf \
    problems/klaus/problem_statement/sample2.pdf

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

problems/arboreal/problem_statement/sample1.pdf:
	cd problems/arboreal && ./create-images.sh
problems/arboreal/problem_statement/sample2.pdf:
	cd problems/arboreal && ./create-images.sh
problems/arboreal/problem_statement/sample3.pdf:
	cd problems/arboreal && ./create-images.sh
problems/arboreal/problem_statement/sample4.pdf:
	cd problems/arboreal && ./create-images.sh
problems/bricks/problem_statement/sample1.pdf:
	cd problems/bricks && ./create-images.sh
problems/bricks/problem_statement/sample2.pdf:
	cd problems/bricks && ./create-images.sh
problems/bricks/problem_statement/sample3.pdf:
	cd problems/bricks && ./create-images.sh
problems/klaus/problem_statement/sample1.pdf:
	cd problems/klaus && ./create-images.sh
problems/klaus/problem_statement/sample2.pdf:
	cd problems/klaus && ./create-images.sh
