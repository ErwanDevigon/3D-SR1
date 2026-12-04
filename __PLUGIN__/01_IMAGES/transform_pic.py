from PIL import Image
import os

dirlist = os.listdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), "_INPUT_", "ICONS-3DSR1"))

print "#include \"stimgfarm.h\""

print "stImgFarm imgfarm;"
print "std::map<wxString, wxImage *> stImgFarm::data;"

id_pic = 0
dic_pic = {}
dic_size = {}

for fname in dirlist:
    try:
        im = Image.open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "_INPUT_", "ICONS-3DSR1", fname))
    except IOError:
        continue

    print "unsigned char data_{}[] = ".format(id_pic) + "{"
    
    pix = list(im.getdata())

    i = 0
    while True:
        if i == len(pix) - 1:
            print pix[i][0], ",", pix[i][1], ",", pix[i][2]
            break
        else:
            print pix[i][0], ",", pix[i][1], ",", pix[i][2], ","
            
        i += 1

    print "};"

    dic_pic[id_pic] = fname
    dic_size[id_pic] = im.size

    id_pic += 1

    

print "void stImgFarm::init() {"

print "wxImage *img;"

while id_pic != 0:
    id_pic -= 1
    print "img = new wxImage({}, {});".format(dic_size[id_pic][0], dic_size[id_pic][1])
    print "img->SetData(data_{});".format(id_pic)
    print "data[L\"" + dic_pic[id_pic] + "\"] = img;"

    

print "}"
