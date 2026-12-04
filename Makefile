EXES=setfin.exe setxfin.exe throwfin.exe setcxx.exe setxcxx.exe

all: $(EXES)

# Without -EHs, destructors are skipped, but __finally still works.

$(EXES): $(@B).cpp
 cl -EHs $** -link -incremental:no

clean:
 del *.exe *.obj *.pdb *.ilk

test: $(EXES)
 !$**
