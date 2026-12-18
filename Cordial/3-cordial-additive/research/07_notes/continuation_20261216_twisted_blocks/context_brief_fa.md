# خلاصهٔ ادامهٔ پژوهش

مرحلهٔ فعال continuation_20261216_twisted_blocks است. هدفِ تمام هسته‌های منتظم و همهٔ m,k>0 هنوز کامل نشده؛ نمونهٔ منفی علا نداریم. درجه‌های بی‌قید قبلی و همهٔ n<=10 حفظ‌اند. قضیهٔ هر هسته با m,k>=n min(t,n-t) در مرحلهٔ unrestricted_outer و قضیهٔ تمام هسته‌های گردشی برای همهٔ n,t,m,k در مرحلهٔ small_bases محفوظ‌اند.

قضیهٔ جدید: n=3N+r،r=0,1,2. هر طرف به N سه‌تاییِ مرتب و r منفرد تقسیم شود. هر بلوک3×3 دوبخشی منظم و اتصال منفرد به سه‌تایی all-or-none باشد. بلوکd1 جایگشت y=sigma*x+a وd2 متمم آن است. sigma=-1 بلوکِ نامتعادل می‌دهد، وزن+1 برایd1 و-1 برایd2. اگر گرافِ این بلوک‌ها جنگل وW=sumweights مضرب3 باشد، برای تمامm,k>0 جواب داریم. همهٔ هسته‌ها الزاماً این شرط‌ها را ندارند.

فرمول raw: B_i,x=x+u_i، C_j,y=y+v_j mod3. سهمd0=0,d3=3U,d1sigma+=U,d2sigma+=2U,d1sigma-=3e_z,d2sigma-=3U-3e_z،z=a+u+v. مثبت و منفی را جفت کنید باtarget0؛ اضافی‌ها بهتعدادبرابرtarget012. سپس روی هرtree ریشهphase0 وnextphase=target-a-current mod3. این معادلات چونtreeاست سازگارند. سهمsigned uniform می‌شود. singleton/triple uniformاست. fixedblockregular tau=tmod3 بهدلیلregularityوقسمت3تایی. r1fixed0 هرطرف؛r2counts1,2 هرطرف،tau1 رنگCمنفی‌رنگBهمتایmatching؛tau0/2Cهمان1,2. middlecanonical وcore(K+s,K,K) می‌شود؛common81completion allouter را می‌دهد. متممweightsبرعکس،W→-W،forestثابت؛freshlabels ممکن استلازمباشد.

نمونهn11 N3r2: fixedC0 بهBtriple0،fixedC1 بهBtriple1 ودوگان. D4=[[1,1,1],[1,1,1],[1,1,2]] باfixedmatching؛D5=[[1,1,2],[1,2,1],[2,1,2]] باfixedcomplete. سهbadcell(0,0),(0,1),(1,0) همهsigma-،باقیsigma+؛W3،forestL. هرa_ij آزاد. compdegree7/6. signedrectangleمنفی ⇒هیچorder3actionکههرtripleداده‌شدهراsetwiseحفظ وrotateکندنیست؛NOTnoautomorphismatall. Thus actual extension beyond requiring these fibers be automorphism orbits.

Code twisted_blocks.py verifies conditions+phaseconstruct+fullverify. construct_with_blocks.py tries it then siblingsmall_bases/solve_core.py, then all earlier methods. UNKNOWNnotNO. Optional exactunlimited finite graphdecider not infiniteproof. make_examples createsfourgraphs+36basecerts. validate_blocks126localidentities,231regularcores,220nonemptydefects,2530fullwalks incl219comp,nmax36,72allowedresiduecombos. No dependencies beyondstdlib+publishedsiblingcommoncode.

Next gap: no universal partition theorem; random regular graphs typically violate local3x3biregularity. Do not infer generic4/5/6/7 solved justfromthese n11families. Strongcorecriterion not proved necessary. Existing fixedBparityobstructions refer prescribedlabels, notnegativegraphs. Need further argument for arbitrary cores at six small unordered outer bases.

Release completed 2026-12-18. Explicit extension n=11+6h, h>=0, degrees4,5,n-5,n-4; added quotient blocks [[2,2],[2,2]] / [[3,2],[2,3]], all new sigma+. Tests h0..12:52 cores,468 full walks,nmax83. Main47 pages/18 chapters, appendix88 pages. The phase folder retains its 2026-12-16 research start date.
