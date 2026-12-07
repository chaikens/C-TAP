wget  https://repo.anaconda.com/miniconda/Miniconda3-latest-Linux-x86_64.sh

chmod 755 Miniconda3-latest-Linux-x86_64.sh

./Miniconda3-latest-Linux-x86_64.sh 
sudo mkdir /usr/local/miniconda3
sudo chown ctap.ctap /usr/local/miniconda3/
conda create -n ctap-vis python=3.12.3 numpy matplotlib jupyter
conda install scipy

conda self update
 1943  conda install scipy
 1945  conda install wand

 conda config --remove channels  https://repo.anaconda.com/pkgs/main/linux-64
 1955  conda config --show-sources
