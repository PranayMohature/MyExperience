# Excel Analyzer

## Goals

* Analyze mutiple excel files, and gnerate a report from thoese execels.
* Every excel file has the same format for parsing.
* May using any languages to implement this tool. ( may considering Python )
* Simple GUI is required.(input mutiple execel, output location, generating final output function)

## Execel Explain

* Focus Data on Column  <strong style="color: #ff0000;">A</strong>, <strong style="color: #ff0000;">B</strong>, <strong style="color: #ff0000;">S</strong> 
![img1](imgs/exce_1.png)
    * <strong style="color: #ff0000;">A</strong>: ID
    * <strong style="color: #ff0000;">B</strong>: Compnay
    * <strong style="color: #ff0000;">S</strong>: Price
* All data in the Execel should have the same company name.
* Data Start from the <strong style="color: #ff0000;">row 5</strong>

* Each row is considering as a data item. 
* Row with these two is discard. (Mark as red block below)
![img1](imgs/exce_2.png)
* Row with empty <strong style="color: #ff0000;">ID</strong> column using the same name as the most previous  <strong style="color: #ff0000;">ID</strong> field which is having none-empty data. 
    * Ex:  For Row 20: will result in 3 datas. with the same ID
        //ID,    Company,    Price  
        { 2PBL03I00010, 巨曜, 1000 },
        { 2PBL03I00010, 巨曜, 1000 },
        { 2PBL03I00010, 巨曜, 1000 }
![img1](imgs/exec_3.png)
* The Ending of the table is determined by the column <strong style="color: #ff0000;">D</strong> start with the word "<strong style="color: #076833ff;">銷貨合計:</strong>"
![img1](imgs/exec_4.PNG)

* After Parsing a Data will Result in a Sets of data Pairs. 
    * consist of ID,  Company,  Price 

## Generating the final Report.

* The final report is looks like <strong style="color: #0a399eff;">FinalReport_Sample.xlsx</strong> in the repo.
* Report maybe in csv format (execel is better!)
* Based on specific ID rules to category data sets to calcualte the summation of price.
    * ID Rule Describe:
    ![img1](imgs/exec_5.PNG)
    * The Blue circle <strong style="color: #ff0000;">row 2</strong> above represent the ID filter rule
    * <strong style="color: #ff0000;">row 3</strong> represent the Category Name for the filter rule.
    * from <strong style="color: #ff0000;">row 4</strong> each row represent an execel files input(one file per company).
    * Most rules are  <strong style="color: #9e0a8aff;">prefix</strong> policy:
      ex: **8PM (Exclude 8PMC),8PMC,8PS,8PE,8PH,8HP5,8HP2,8HU,8WIA,8WIM,8D0**
    * <strong style="color: #9e0a8aff;">fix character</strong> policy category (indicate as below img):
        ![img1](imgs/exec_6.PNG)
      ex:8SA_ _ _ _ _0  :>  start with "8SA" , ending with "0", middle any characters.
                         total length is fix in 4+ 5( six underlines) => 9 characters.
* Calculate summation based on the ID filter category.
    * EX: For <strong style="color: #0a9e65ff;">F4</strong> data in final output.
        Calculate the price summation which ID prefix is **8PMC**.
        For  <strong style="color: #0a9e65ff;">G4</strong> data in final output.
        Calculate the price summation which ID prefix is **8PE**.