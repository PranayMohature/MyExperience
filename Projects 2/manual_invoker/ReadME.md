# GOALS Path 1:

## 1. Convert manual files (.pdf) to chm files
    Other manual format is fine such as htmls
    
## 2. Offering a dll or exe to invoking access manual with given chapter
        

## 3. Futhter Description for the output chm or htmls in json fomrat
ex:
```json
{
    "manual_infos_eng":[
        {
            "file":"01_M_PLC_CPU_Unit_User_Manual_en_20250311.pdf",
            "chapters":[
                "ch-1-1.html","ch-1-2.html"
            ],
            "out":"01_out.chm"
        }
    ],
    "manual_infos_cht":[

    ]
}
```

### Current Idea: 
* Maybe consider pdf->chm(or htmls)
* You can using any language you like. (python, other exe ....etc)
* There are many thirdparty tool or script offering such function, plz survey the best one that preserved the origin format and output quality as good as possible.
* The whole process may need extra code for analyze output to get the chapter informations for main gui to 
directly show correspondence page when needed.


# GOALS Path 2:

## 1. Writing An DLL GUI can display manaul's pdf
## 2. Client Can Specify Show the correspondence chapter or page
* Using Qt5.6 is better. 
* Considering using poppler for PDF render. [Poppler Official](https://poppler.freedesktop.org)
* User can support copy the text is better. ( seems need extra work for mouse interaction )
* Offering Zoom in/out for viewer. 
* Selecting Manual Books. (maybe display in menu bar)
* Final GUI can looks like:

    ![Sample](img/demo.png)

## API prototype:
```c++
    //langtype:  en, zh-tw, zh-cn...etc 
    //bookid:    which bookid is about to show
    //index:     chapter or page to be displaying
    bool ManualDisplay(int langtype, int bookid, int index );
```

## Some thoughts:
* If using Qt. u can embedded all the pdfs into resource files
* May create a json file to specify the loaded manual info. (such as: bookid, chapter infos)
    * Easier for client invoking directly
