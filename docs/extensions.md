Authors:  <br>
Red Hot C++ peppers  <br>
Sakif Khan <br>
Gavin Rose  <br>
Abdul Adboullah  <br>
Hassan Fares  <br>

Overview <br>
Our project implemented new customizable filters to the program. These filters can be used to alter images and videos, which can be exported and saved in different video or image formats. Additionally to add to user experience we implemented new UI elements in the form of 'filter intensity' buttons which can be used to change how prominant a specific filter is. 

User Documentation: 
1. Run application with desired photos/videos 
2. select desired filter 
3. use 'filter intensity' buttons to adjust to adjust filter 
4. select media type then hit export photo/video once complete 

Developer Documentation

![Architecture diagram](images/UML1.png)

![Architecture diagram](images/UML2.png)


If other developers desire to take on this project and extend or modify its features, the main feature and classes they would need to extend would be related to the IntensityMenuModel, IntensityMenuController. These classes contain the main logic for our 'intensity' attribute and 
the additional UI elements that adjust and implement it. 
