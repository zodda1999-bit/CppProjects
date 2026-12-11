//
// Created by Ziad on 12/11/2026.
//

#ifndef CPPPROJECTS_MATRIX_H
#define CPPPROJECTS_MATRIX_H


#include <iostream>
#include <tuple>
#include <stdexcept>
#include <cmath>
#include <vector>
class Matrix {
protected:
    std::vector<std::vector<double>> data;
    long rows;
    long columns;
    std::tuple<int,int> dimensions;
    double det2x2() const {
        double deter= (data[0][0]*data[1][1])-(data[0][1]*data[1][0]);
        return deter;
    }
    Matrix deleterow(int rowindex) const {
        Matrix matrix= *this;
        if (rowindex >=0 && rowindex <matrix.data.size()) {
            matrix.data.erase(matrix.data.begin()+rowindex);
        }
        return Matrix(matrix.data);
    }
    Matrix deletecolumn(int columnindex) const {
        std::vector<std::vector<double>> mod_data=data;
        for (int i=0;i<rows;i++) {
        std::vector<double> row= mod_data[i];
        row.erase(row.begin()+columnindex);
        mod_data[i]=row;
    }
        return Matrix(mod_data);
    }

public:

    Matrix(const std::vector<std::vector<double>>& data): data(data) {
        rows=data.size();
        if (rows==0) {columns=0;} else {columns=data[0].size();}
        dimensions = std::make_tuple(rows,columns);
    }
    Matrix()=default;
    std::vector<std::vector<double>> getData() const {
        return this->data;
    }
    long getRows() const {
        return this->rows;
    }
    long getColumns() const {
        return this->columns;
    }
    bool operator==(const Matrix& other) const {
        if (data== other.data) {return true;} else {return false;}
    }
    friend std::ostream& operator<<(std::ostream& os,const Matrix& matrix) {
        for (int i=0;i<matrix.rows;i++) {
            for (int j=0;j<matrix.columns;j++) {
                os << matrix.data[i][j] << ' ';
            }
            os << std::endl;
        }
        return os;
    }
    std::vector<double>& operator[] (int index) {
        return data[index];
    }
    Matrix operator+( const Matrix& other) const {
        std::vector<std::vector<double>> matrix(rows,std::vector<double>(columns) );
        if (dimensions != other.dimensions) {
            throw std::logic_error("Matrices must have equal dimensions to be added to eachother");
        }
        for (int i=0;i<rows;i++) {
            for (int j=0;j<columns;j++) {
                matrix[i][j]=data[i][j] + other.data[i][j];
            }
        }
        return Matrix(matrix);
    }
    Matrix operator-(const Matrix& other) const {
        std::vector<std::vector<double>> matrix(rows,std::vector<double>(columns) );
        if (dimensions != other.dimensions) {
            throw std::logic_error("Matrices must have equal dimensions to be subtracted from eachother");
        }
        for (int i=0;i<rows;i++) {
            for (int j=0;j<columns;j++) {
                matrix[i][j]=data[i][j] - other.data[i][j];
            }
        }
        return Matrix(matrix);
    }
    Matrix operator* (const Matrix& other) const {
            std::vector<std::vector<double>> resultmatrix(rows);
            Matrix transposedother= other.transpose();
            if ( columns != transposedother.columns )
            {throw std::logic_error("can't multiply matrices that don't match in opposite dimensions.");}
            for (int i =0;i<rows;i++) {
                std::vector<double> resultrow(transposedother.rows);
                for (int j=0;j<transposedother.rows;j++) {
                    double resultnum=0;
                    for (int k=0;k<transposedother.columns;k++) {
                        resultnum+=(data[i][k]*transposedother.data[j][k]);
                    }
                    resultrow[j]=resultnum;
                }
                resultmatrix[i]=resultrow;
            }
            return Matrix(resultmatrix);
    }
    Matrix operator*(double other) const {
        std::vector<std::vector<double>> resultmatrix(rows,std::vector<double>(columns));
        for (int i = 0;i<rows;i++) {
            for (int j=0;j< columns; j++) {
                resultmatrix[i][j]=(data[i][j])*other;
            }
        }
        return Matrix(resultmatrix);
    }
    Matrix operator/ (double other) const {
        std::vector<std::vector<double>> resultmatrix(rows,std::vector<double>(columns));
        for (int i = 0;i<rows;i++) {
            for (int j=0;j< columns; j++) {
                resultmatrix[i][j]=(data[i][j])/other;
            }
        }
        return Matrix(resultmatrix);
    }
    Matrix transpose() const {
        std::vector<std::vector<double>> x (columns,std::vector<double>(rows));
        for (int i=0;i<rows;i++) {
            for (int j=0;j<columns;j++) {
                x[j][i]=data[i][j];
            }
        }
        return Matrix(x);
}
    double det() const {
        double dettotal=0;
        if (dimensions == std::make_tuple(1,1))
        {return data[0][0];}
        if (dimensions == std::make_tuple(2,2)) {
            return det2x2();
        }
        if (rows != columns) {
            throw std::logic_error("Determinants can only be calculated for square matrices.");
        }
        for (int i=0;i<columns;i++) {
            Matrix matrix= *this;
            double mult=matrix[0][i]*pow(-1,i+2);
            matrix=matrix.deleterow(0);
            matrix=matrix.deletecolumn(i);
            double det=matrix.det();
            dettotal += det*mult;

        }
        return dettotal;
    }


};
inline Matrix operator*(double scalar,const Matrix& other) {
return other*scalar;
}
#endif //CPPPROJECTS_MATRIX_H
